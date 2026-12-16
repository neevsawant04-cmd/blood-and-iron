#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BloodIronTypes.h"
#include "BIACombatWidget.generated.h"
class UBIACombatComponent;
UCLASS() class BLOODANDIRON_API UBIACombatWidget:public UUserWidget
{GENERATED_BODY()
public:
 UFUNCTION(BlueprintCallable) void BindCombat(UBIACombatComponent* Component);
 UFUNCTION(BlueprintCallable) void OnStrikePressed();
 UFUNCTION(BlueprintCallable) void OnGuardPressed();
 UFUNCTION(BlueprintCallable) void OnReadCounterPressed();
 UFUNCTION(BlueprintCallable) void OnSwapWeaponPressed();
 UFUNCTION(BlueprintCallable) void OnRetreatPressed();
 UFUNCTION(BlueprintPure) FString GetFighterSummary()const;
 UFUNCTION(BlueprintPure) FString GetCombatMessage()const;
 UFUNCTION(BlueprintPure) float GetArmStaminaPercent()const;
 UFUNCTION(BlueprintPure) float GetCoreStaminaPercent()const;
 UFUNCTION(BlueprintPure) float GetLegStaminaPercent()const;
 UFUNCTION(BlueprintPure) float GetOpponentStaminaPercent()const;
 UFUNCTION(BlueprintPure) TArray<FString> GetUnlockedMonikers()const;
protected: UPROPERTY(BlueprintReadOnly) TObjectPtr<UBIACombatComponent> CombatComponent;
};
