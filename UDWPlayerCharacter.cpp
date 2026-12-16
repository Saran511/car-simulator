#include "UDWPlayerCharacter.h"
#include "UDWVehiclePawn.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

AUDWPlayerCharacter::AUDWPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
}

AUDWVehiclePawn* AUDWPlayerCharacter::FindNearbyVehicle(float Radius) const
{
	TArray<AActor*> FoundVehicles;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AUDWVehiclePawn::StaticClass(), FoundVehicles);

	AUDWVehiclePawn* Best = nullptr;
	float BestDistSq = Radius * Radius;

	for (AActor* Actor : FoundVehicles)
	{
		AUDWVehiclePawn* Veh = Cast<AUDWVehiclePawn>(Actor);
		if (!Veh) continue;
		const float DistSq = FVector::DistSquared(GetActorLocation(), Veh->GetActorLocation());
		if (DistSq <= BestDistSq)
		{
			BestDistSq = DistSq;
			Best = Veh;
		}
	}
	return Best;
}

void AUDWPlayerCharacter::InteractOrToggleVehicle()
{
	if (CurrentVehicle)
	{
		ExitVehicle();
		return;
	}

	if (AUDWVehiclePawn* Nearby = FindNearbyVehicle())
	{
		EnterVehicle(Nearby);
	}
}

void AUDWPlayerCharacter::EnterVehicle(AUDWVehiclePawn* TargetVehicle)
{
	if (!TargetVehicle) return;
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	CurrentVehicle = TargetVehicle;
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	GetCharacterMovement()->DisableMovement();
	AttachToComponent(TargetVehicle->DriverSeatSocket, FAttachmentTransformRules::SnapToTargetNotIncludingScale);

	PC->Possess(TargetVehicle);
}

void AUDWPlayerCharacter::ExitVehicle()
{
	if (!CurrentVehicle) return;
	APlayerController* PC = Cast<APlayerController>(CurrentVehicle->GetController());
	AUDWVehiclePawn* ExitingVehicle = CurrentVehicle;
	CurrentVehicle = nullptr;

	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	const FVector SafePos = ExitingVehicle->ExitPointSocket
		? ExitingVehicle->ExitPointSocket->GetComponentLocation()
		: ExitingVehicle->GetActorLocation() + ExitingVehicle->GetActorRightVector() * 240.0f + FVector(0, 0, 80.0f);

	SetActorLocation(SafePos);
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	if (PC)
	{
		PC->Possess(this);
	}
}
