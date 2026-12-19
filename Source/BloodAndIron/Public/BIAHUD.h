#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "BIAHUD.generated.h"

UCLASS()
class BLOODANDIRON_API ABIAHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
