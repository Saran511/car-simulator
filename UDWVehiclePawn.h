#pragma once

#include "CoreMinimal.h"
#include "ChaosWheeledVehiclePawn.h"
#include "UDWVehiclePawn.generated.h"

USTRUCT(BlueprintType)
struct FUDWVehicleTuning
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 EngineStage = 1; // 1..5

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 TireCompoundIndex = 0; // 0: Street, 1: Slicks, 2: Offroad

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BodyKitIndex = 0; // 0: Stock, 1: Street, 2: GT Wing, 3: Baja

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor PaintColor = FLinearColor(0.22f, 0.74f, 0.97f, 1.0f);
};

UCLASS()
class ULTIMATEDRIVEWORLD_API AUDWVehiclePawn : public AChaosWheeledVehiclePawn
{
	GENERATED_BODY()

public:
	AUDWVehiclePawn();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UDW|Vehicle")
	FName VehicleId = TEXT("sedan");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UDW|Vehicle")
	FUDWVehicleTuning Tuning;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UDW|Seat")
	USceneComponent* DriverSeatSocket;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UDW|Seat")
	USceneComponent* ExitPointSocket;

	UFUNCTION(BlueprintCallable, Category = "UDW|Tuning")
	void ApplyTuning(const FUDWVehicleTuning& NewTuning);

	UFUNCTION(BlueprintImplementableEvent, Category = "UDW|Tuning")
	void OnTuningVisualsUpdated(const FUDWVehicleTuning& UpdatedTuning);

	UFUNCTION(BlueprintCallable, Category = "UDW|Drive")
	void SetThrottleInput(float Value);

	UFUNCTION(BlueprintCallable, Category = "UDW|Drive")
	void SetSteeringInput(float Value);

	UFUNCTION(BlueprintCallable, Category = "UDW|Drive")
	void SetHandbrakeInput(bool bBraking);

	UFUNCTION(BlueprintCallable, Category = "UDW|Drive")
	float GetSpeedKmh() const;
};
