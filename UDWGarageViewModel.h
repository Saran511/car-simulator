#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "UDWVehiclePawn.h"
#include "UDWGarageViewModel.generated.h"

UCLASS(BlueprintType)
class ULTIMATEDRIVEWORLD_API UDWGarageViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, FieldNotify, Category = "UDW|Garage")
	int32 PlayerCash = 15000;

	UPROPERTY(BlueprintReadWrite, FieldNotify, Category = "UDW|Garage")
	FName SelectedVehicleId = TEXT("sedan");

	UPROPERTY(BlueprintReadWrite, FieldNotify, Category = "UDW|Garage")
	FUDWVehicleTuning WorkingTuning;

	UFUNCTION(BlueprintCallable, Category = "UDW|Garage")
	bool TryUpgradeEngine(int32 Cost)
	{
		if (WorkingTuning.EngineStage >= 5 || PlayerCash < Cost) return false;
		PlayerCash -= Cost;
		WorkingTuning.EngineStage += 1;
		UEVM_BROADCAST_FIELD_VALUE_CHANGED(PlayerCash);
		UEVM_BROADCAST_FIELD_VALUE_CHANGED(WorkingTuning);
		return true;
	}

	UFUNCTION(BlueprintCallable, Category = "UDW|Garage")
	void SetPaintColor(FLinearColor NewColor)
	{
		WorkingTuning.PaintColor = NewColor;
		UEVM_BROADCAST_FIELD_VALUE_CHANGED(WorkingTuning);
	}
};
