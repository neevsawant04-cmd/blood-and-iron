#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BIACharacter.generated.h"
class UBIACombatComponent;
UCLASS() class BLOODANDIRON_API ABIACharacter final:public ACharacter
{GENERATED_BODY()
public:
 ABIACharacter();
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Simulation") TObjectPtr<UBIACombatComponent> CombatComponent;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Movement") float WalkSpeed=430.0f;
 void MoveForward(float Value); void MoveRight(float Value); void PerformStrike(); void PerformGuard(); void PerformReadCounter(); void PerformWeaponSwap(); void PerformRetreat();
protected: virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
};
