#include "AircraftPatrolSpawner.h"
#include "AutonomousAircraft.h"
#include "Components/ArrowComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"
#include "Engine/TriggerBox.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AAircraftPatrolSpawner::AAircraftPatrolSpawner()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);
    SpawnPoint = CreateDefaultSubobject<UArrowComponent>(TEXT("SpawnPoint"));
    SpawnPoint->SetupAttachment(SceneRoot);
    SpawnPoint->SetRelativeLocation(FVector(-350000.0, 0.0, 60000.0));
    SpawnPoint->ArrowSize = 20.0f;
    SpawnPoint->ArrowColor = FColor::Green;
    DespawnPoint = CreateDefaultSubobject<UArrowComponent>(TEXT("DespawnPoint"));
    DespawnPoint->SetupAttachment(SceneRoot);
    DespawnPoint->SetRelativeLocation(FVector(-380000.0, 0.0, 60000.0));
    DespawnPoint->SetRelativeRotation(FRotator(0.0, 180.0, 0.0));
    DespawnPoint->ArrowSize = 20.0f;
    DespawnPoint->ArrowColor = FColor::Red;
}

void AAircraftPatrolSpawner::BeginPlay()
{
    Super::BeginPlay();
    if (HasAuthority() && bAutoStart) StartCycle();
}

void AAircraftPatrolSpawner::StartCycle()
{
    if (!HasAuthority() || bCycleRunning) return;
    bCycleRunning = true;
    if (!IsValid(ActiveAircraft)) ScheduleSpawn(InitialDelaySeconds);
}

void AAircraftPatrolSpawner::StopCycle(bool bRemoveCurrentAircraft)
{
    if (!HasAuthority()) return;
    bCycleRunning = false;
    GetWorldTimerManager().ClearTimer(SpawnTimer);
    if (bRemoveCurrentAircraft && IsValid(ActiveAircraft))
    {
        AAutonomousAircraft* Previous = ActiveAircraft;
        ActiveAircraft = nullptr;
        Previous->OnDestroyed.RemoveDynamic(this, &AAircraftPatrolSpawner::OnAircraftDestroyed);
        Previous->Destroy();
    }
}

void AAircraftPatrolSpawner::ScheduleSpawn(double Delay)
{
    if (!bCycleRunning || !HasAuthority() || IsValid(ActiveAircraft)) return;
    GetWorldTimerManager().ClearTimer(SpawnTimer);
    const double SafeDelay = FMath::IsFinite(Delay) ? FMath::Max(Delay, 0.0) : 5.0;
    if (SafeDelay <= 0.0) SpawnAircraft();
    else GetWorldTimerManager().SetTimer(SpawnTimer, this,
        &AAircraftPatrolSpawner::SpawnAircraft, static_cast<float>(SafeDelay), false);
}

void AAircraftPatrolSpawner::SpawnAircraft()
{
    if (!HasAuthority() || !bCycleRunning || IsValid(ActiveAircraft)) return;
    if (!AircraftClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("AircraftPatrolSpawner %s: select Aircraft Class in Details."), *GetName());
        ScheduleSpawn(FMath::Max(FailedSpawnRetrySeconds, 1.0));
        return;
    }
    const AAutonomousAircraft* Template = AircraftClass->GetDefaultObject<AAutonomousAircraft>();
    FCollisionQueryParams Query(SCENE_QUERY_STAT(AircraftSpawn), false, this);
    const FTransform Transform = IsValid(SpawnMarker)
        ? FTransform(SpawnMarker->GetActorQuat(), SpawnMarker->GetActorLocation())
        : FTransform(SpawnPoint->GetComponentQuat(), SpawnPoint->GetComponentLocation());
    const FVector ReturnLocation = IsValid(DespawnMarker)
        ? DespawnMarker->GetActorLocation()
        : DespawnPoint->GetComponentLocation();
    const UBoxComponent* Zone = IsValid(PatrolZone)
        ? Cast<UBoxComponent>(PatrolZone->GetCollisionComponent())
        : nullptr;
    if (!IsValid(Zone))
    {
        UE_LOG(LogTemp, Warning, TEXT("AircraftPatrolSpawner %s: assign a Trigger Box to Patrol Zone."), *GetName());
        ScheduleSpawn(FMath::Max(FailedSpawnRetrySeconds, 1.0));
        return;
    }
    const FVector Extent = Template->FlightBody->GetUnscaledBoxExtent();
    if (GetWorld()->OverlapBlockingTestByChannel(Transform.GetLocation(), Transform.GetRotation(),
        ECC_Pawn, FCollisionShape::MakeBox(Extent), Query))
    {
        ScheduleSpawn(FMath::Max(FailedSpawnRetrySeconds, 1.0));
        return;
    }
    auto* Plane = GetWorld()->SpawnActorDeferred<AAutonomousAircraft>(AircraftClass, Transform,
        this, nullptr, ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding);
    if (!IsValid(Plane)) { ScheduleSpawn(FMath::Max(FailedSpawnRetrySeconds, 1.0)); return; }
    ActiveAircraft = Plane;
    Plane->OnDestroyed.AddDynamic(this, &AAircraftPatrolSpawner::OnAircraftDestroyed);
    Plane->bShowFlightRoute = bShowFlightRoutes;
    // Preserve oriented/scaled patrol bounds, but keep aircraft physical root at scale 1.
    Plane->ConfigureMission(Zone->GetComponentTransform(), Zone->GetUnscaledBoxExtent(),
        ReturnLocation, PatrolDurationSeconds, RandomSeed + TotalSpawned);
    ++TotalSpawned;
    UGameplayStatics::FinishSpawningActor(Plane, Transform);
    if (!IsValid(Plane) || Plane->IsActorBeingDestroyed())
    {
        // OnDestroyed normally schedules the retry/cooldown; never create a second timer.
        if (ActiveAircraft == Plane) OnAircraftDestroyed(Plane);
    }
}

void AAircraftPatrolSpawner::OnAircraftDestroyed(AActor* DestroyedActor)
{
    if (ActiveAircraft != DestroyedActor) return;
    ActiveAircraft = nullptr;
    if (bCycleRunning && HasAuthority()) ScheduleSpawn(FMath::Max(RespawnDelaySeconds, 1.0));
}

void AAircraftPatrolSpawner::EndPlay(const EEndPlayReason::Type Reason)
{
    bCycleRunning = false;
    GetWorldTimerManager().ClearTimer(SpawnTimer);
    if (IsValid(ActiveAircraft))
    {
        ActiveAircraft->OnDestroyed.RemoveDynamic(this, &AAircraftPatrolSpawner::OnAircraftDestroyed);
        ActiveAircraft->Destroy();
        ActiveAircraft = nullptr;
    }
    Super::EndPlay(Reason);
}
