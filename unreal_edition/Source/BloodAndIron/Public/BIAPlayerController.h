#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BIAPlayerController.generated.h"
UCLASS() class BLOODANDIRON_API ABIAPlayerController:public APlayerController
{GENERATED_BODY()
protected: virtual void BeginPlay() override;
};
