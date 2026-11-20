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

// Create the components and set the initial defaults.
AAircraftPatrolSpawner::AAircraftPatrolSpawner()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;

    // Spawn and return markers.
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


// Set up the component or actor when play begins.
void AAircraftPatrolSpawner::BeginPlay()
{
    Super::BeginPlay();
    if (HasAuthority() && bAutoStart) StartCycle();
}


// Enable the repeating aircraft spawn cycle.
// Repeated calls do not start a second cycle.
void AAircraftPatrolSpawner::StartCycle()
{
    if (!HasAuthority() || bCycleRunning) return;

    bCycleRunning = true;
    if (!IsValid(ActiveAircraft)) ScheduleSpawn(InitialDelaySeconds);
}


// Stop spawning and optionally remove the currently active aircraft.
// Pending spawn timers are cancelled; removing the active aircraft is optional.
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


// Set the timer for the next permitted aircraft spawn.
// A timer is scheduled only while the cycle is enabled and no aircraft is active.
void AAircraftPatrolSpawner::ScheduleSpawn(double Delay)
{
    if (!bCycleRunning || !HasAuthority() || IsValid(ActiveAircraft)) return;

    GetWorldTimerManager().ClearTimer(SpawnTimer);
    const double SafeDelay = FMath::IsFinite(Delay) ? FMath::Max(Delay, 0.0) : 5.0;
    if (SafeDelay <= 0.0) SpawnAircraft();
    else GetWorldTimerManager().SetTimer(SpawnTimer, this,
        &AAircraftPatrolSpawner::SpawnAircraft, static_cast<float>(SafeDelay), false);
}


// Validate spawn markers, create an aircraft, and configure its mission.
// Mission markers and patrol bounds are assigned before deferred construction finishes.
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
    const ATriggerBox* ExitTrigger = IsValid(DespawnMarker) ? Cast<ATriggerBox>(DespawnMarker.Get()) : nullptr;
    const UBoxComponent* ExitBox = IsValid(ExitTrigger)
        ? Cast<UBoxComponent>(ExitTrigger->GetCollisionComponent())
        : nullptr;

    // The mission needs a valid patrol box before an aircraft can be created.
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

    // Create the aircraft before finishing its construction.
    auto* Plane = GetWorld()->SpawnActorDeferred<AAutonomousAircraft>(AircraftClass, Transform,
        this, nullptr, ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding);
    if (!IsValid(Plane)) { ScheduleSpawn(FMath::Max(FailedSpawnRetrySeconds, 1.0)); return; }
    ActiveAircraft = Plane;
    Plane->OnDestroyed.AddDynamic(this, &AAircraftPatrolSpawner::OnAircraftDestroyed);
    Plane->bShowFlightRoute = bShowFlightRoutes;
    TArray<FVector> ExitApproachPoints;
    if (IsValid(ExitBox))
    {
        for (const AActor* Marker : ExitApproachMarkers)
        {
            if (!IsValid(Marker) || Marker == DespawnMarker.Get()) continue;
            const FVector Point = Marker->GetActorLocation();
            if (Point.ContainsNaN() || FVector::DistSquared2D(Point, ExitBox->GetComponentLocation()) < FMath::Square(100.0))
                continue;
            if (ExitApproachPoints.IsEmpty() || !ExitApproachPoints.Last().Equals(Point))
            {
                const int32 RouteIndex = ExitApproachPoints.Add(Point);
                if (bShowFlightRoutes)
                    UE_LOG(LogTemp, Log, TEXT("Exit route %s / %s: marker[%d] %s at %s."),
                        *GetActorNameOrLabel(), *Plane->GetName(), RouteIndex,
                        *Marker->GetActorNameOrLabel(), *Point.ToCompactString());
            }
        }
    }
    if (bShowFlightRoutes)
    {
        const FString ExitName = IsValid(DespawnMarker) ? DespawnMarker->GetActorNameOrLabel() : TEXT("DespawnPoint");
        const FVector ExitPosition = IsValid(ExitBox) ? ExitBox->GetComponentLocation() : ReturnLocation;
        UE_LOG(LogTemp, Log, TEXT("Exit route %s / %s: exit %s at %s; %d approach marker(s); volume=%d."),
            *GetActorNameOrLabel(), *Plane->GetName(), *ExitName, *ExitPosition.ToCompactString(),
            ExitApproachPoints.Num(), IsValid(ExitBox) ? 1 : 0);
    }

    // Preserve oriented/scaled patrol bounds, but keep aircraft physical root at scale 1.
    const UBoxComponent* ReentryBox = IsValid(F18ReentryZone)
        ? Cast<UBoxComponent>(F18ReentryZone->GetCollisionComponent()) : nullptr;
    Plane->ConfigureMission(Zone->GetComponentTransform(), Zone->GetUnscaledBoxExtent(),
        ReturnLocation, PatrolDurationSeconds, RandomSeed + TotalSpawned, ExitBox, ExitApproachPoints, ReentryBox);
    ++TotalSpawned;
    UGameplayStatics::FinishSpawningActor(Plane, Transform);
    if (!IsValid(Plane) || Plane->IsActorBeingDestroyed())
    {
        // OnDestroyed normally schedules the retry/cooldown; never create a second timer.
        if (ActiveAircraft == Plane) OnAircraftDestroyed(Plane);
    }
}


// Clear the active aircraft and schedule the next spawn.
void AAircraftPatrolSpawner::OnAircraftDestroyed(AActor* DestroyedActor)
{
    if (ActiveAircraft != DestroyedActor) return;

    ActiveAircraft = nullptr;
    if (bCycleRunning && HasAuthority()) ScheduleSpawn(FMath::Max(RespawnDelaySeconds, 1.0));
}


// Clear timers, bindings and temporary state when play ends.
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

