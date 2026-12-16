#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BloodIronTypes.h"
#include "BIACombatComponent.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBICombatChanged,const FBICombatState&,State);
UCLASS(ClassGroup=(BloodAndIron),meta=(BlueprintSpawnableComponent)) class BLOODANDIRON_API UBIACombatComponent final:public UActorComponent
{ GENERATED_BODY()
public:
 UBIACombatComponent();
 UPROPERTY(BlueprintAssignable) FBICombatChanged OnCombatChanged;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Fighter") FBIFighterData Fighter;
 UPROPERTY(BlueprintReadOnly,Category="Combat") FBICombatState Combat;
 UFUNCTION(BlueprintCallable) void StartNewJourney(const FBIFighterData& NewFighter);
 UFUNCTION(BlueprintCallable) void PerformAction(EBIAction Action);
 UFUNCTION(BlueprintCallable) bool SaveJourney();
 UFUNCTION(BlueprintCallable) bool LoadJourney();
 UFUNCTION(BlueprintCallable) FString GetSavePath() const;
 UFUNCTION(BlueprintPure) bool CanJoinSect(const FString& Sect) const;
 UFUNCTION(BlueprintPure) float GetWeaponClearance(const FString& Weapon,const FString& Arena) const;
protected:
 virtual void BeginPlay() override;
private:
 void StartCrucible(); void EnemyTurn(EBIAction PlayerAction); void FinishCrucible(bool bWon); void CheckEmergentMonikers(); void PublishState(const FString& Message); TArray<FString> GetNames(const TCHAR* Key) const; FRandomStream Random;
};
