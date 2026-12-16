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
protected: virtual void BeginPlay() override;
};
