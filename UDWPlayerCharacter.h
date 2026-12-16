#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "UDWPlayerCharacter.generated.h"

class AUDWVehiclePawn;

UCLASS()
class ULTIMATEDRIVEWORLD_API AUDWPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AUDWPlayerCharacter();

	UFUNCTION(BlueprintCallable, Category = "UDW|Vehicle")
	void InteractOrToggleVehicle();

	UFUNCTION(BlueprintCallable, Category = "UDW|Vehicle")
	void EnterVehicle(AUDWVehiclePawn* TargetVehicle);

	UFUNCTION(BlueprintCallable, Category = "UDW|Vehicle")
	void ExitVehicle();

protected:
	UPROPERTY()
	AUDWVehiclePawn* CurrentVehicle = nullptr;

	AUDWVehiclePawn* FindNearbyVehicle(float Radius = 420.0f) const;
};
