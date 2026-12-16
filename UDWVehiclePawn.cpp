#include "UDWVehiclePawn.h"
#include "ChaosVehicleMovementComponent.h"

AUDWVehiclePawn::AUDWVehiclePawn()
{
	DriverSeatSocket = CreateDefaultSubobject<USceneComponent>(TEXT("DriverSeatSocket"));
	DriverSeatSocket->SetupAttachment(GetMesh());

	ExitPointSocket = CreateDefaultSubobject<USceneComponent>(TEXT("ExitPointSocket"));
	ExitPointSocket->SetupAttachment(GetMesh());
	ExitPointSocket->SetRelativeLocation(FVector(0.0f, -220.0f, 60.0f));
}

void AUDWVehiclePawn::ApplyTuning(const FUDWVehicleTuning& NewTuning)
{
	Tuning = NewTuning;
	if (UChaosVehicleMovementComponent* MoveComp = GetVehicleMovementComponent())
	{
		const float StageMultiplier = 1.0f + (FMath::Clamp(Tuning.EngineStage, 1, 5) - 1) * 0.14f;
		MoveComp->TorqueCurve.EditorCurveData.Reset();
		MoveComp->TorqueCurve.EditorCurveData.AddKey(0.0f, 320.0f * StageMultiplier);
		MoveComp->TorqueCurve.EditorCurveData.AddKey(3500.0f, 540.0f * StageMultiplier);
		MoveComp->TorqueCurve.EditorCurveData.AddKey(6800.0f, 410.0f * StageMultiplier);
	}
	OnTuningVisualsUpdated(Tuning);
}

void AUDWVehiclePawn::SetThrottleInput(float Value)
{
	if (UChaosVehicleMovementComponent* MoveComp = GetVehicleMovementComponent())
	{
		MoveComp->SetThrottleInput(FMath::Clamp(Value, 0.0f, 1.0f));
		MoveComp->SetBrakeInput(Value < 0.0f ? FMath::Abs(Value) : 0.0f);
	}
}

void AUDWVehiclePawn::SetSteeringInput(float Value)
{
	if (UChaosVehicleMovementComponent* MoveComp = GetVehicleMovementComponent())
	{
		MoveComp->SetSteeringInput(FMath::Clamp(Value, -1.0f, 1.0f));
	}
}

void AUDWVehiclePawn::SetHandbrakeInput(bool bBraking)
{
	if (UChaosVehicleMovementComponent* MoveComp = GetVehicleMovementComponent())
	{
		MoveComp->SetHandbrakeInput(bBraking);
	}
}

float AUDWVehiclePawn::GetSpeedKmh() const
{
	return FMath::Abs(GetVelocity().Size()) * 0.036f;
}
