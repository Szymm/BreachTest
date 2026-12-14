// // Copyright (c) 2026 Szymon Jurkowski. All Rights Reserved.


#include "Components/TargetingComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "Interfaces/Targetable.h"

UTargetingComponent::UTargetingComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UTargetingComponent::BeginPlay()
{
    Super::BeginPlay();
}

void UTargetingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    PerformTrace();
}

void UTargetingComponent::PerformTrace()
{
    APlayerController* PlayerController = Cast<APlayerController>(GetOwner());
    if (!PlayerController)
    {
        return;
    }

    FVector ViewLocation;
    FRotator ViewRotation;

    PlayerController->GetPlayerViewPoint(ViewLocation,ViewRotation);

    const FVector TraceStart = ViewLocation;
    const FVector TraceEnd = TraceStart + ViewRotation.Vector() * TraceDistance;

    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(PlayerController->GetPawn());

    FHitResult Hit;
    GetWorld()->LineTraceSingleByChannel(
        Hit,
        TraceStart,
        TraceEnd,
        TraceChannel,
        QueryParams
    );

    const FTargetingResult NewResult = ClassifyHit(Hit);
    if (!IsSameTarget(CurrentTargetingResult, NewResult))
    {
        CurrentTargetingResult = NewResult;
        OnTargetingChanged.Broadcast(CurrentTargetingResult);
    }
}

FTargetingResult UTargetingComponent::ClassifyHit(const FHitResult& Hit) const
{
    FTargetingResult Result = FTargetingResult();

    if (!Hit.bBlockingHit)
    {
        return Result;
    }

    AActor* HitActor = Hit.GetActor();
    UPrimitiveComponent* HitComponent = Hit.GetComponent();

    if (!IsValid(HitActor) || !IsValid(HitComponent))
    {
        return Result;
    }

    Result.HitResult = Hit;
    Result.HitActor = HitActor;
    Result.HitComponent = HitComponent;

    if (HitActor->GetClass()->ImplementsInterface(UTargetable::StaticClass()))
    {
        Result.Type = ITargetable::Execute_GetTargetingType(HitActor, HitComponent);
    }

    return Result;
}

bool UTargetingComponent::IsSameTarget(const FTargetingResult& A, const FTargetingResult& B) const
{
    return A.Type == B.Type && A.HitActor == B.HitActor && A.HitComponent == B.HitComponent;
}

const FTargetingResult& UTargetingComponent::GetCurrentTargetingResult() const
{
    return CurrentTargetingResult;
}

