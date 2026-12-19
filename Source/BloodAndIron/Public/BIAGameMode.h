#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BIAGameMode.generated.h"

class APlayerStart;

UCLASS()
class BLOODANDIRON_API ABIAGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ABIAGameMode();
    virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY() TObjectPtr<APlayerStart> Start;
};
