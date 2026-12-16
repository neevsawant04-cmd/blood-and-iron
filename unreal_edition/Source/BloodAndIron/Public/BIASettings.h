#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "BIASettings.generated.h"
UENUM(BlueprintType) enum class EBIGraphicsPreset:uint8{Low,Medium,High,Ultra};
UCLASS(Config=Game,DefaultConfig) class BLOODANDIRON_API UBIASettings:public UGameUserSettings
{GENERATED_BODY()
public:
 UFUNCTION(BlueprintCallable) void ApplyGraphicsPreset(EBIGraphicsPreset Preset);
 UFUNCTION(BlueprintCallable) void SetResolutionScalePercent(float Percent);
 UFUNCTION(BlueprintCallable) void SetMasterVolume(float Volume);
 UFUNCTION(BlueprintPure) float GetMasterVolume()const{return MasterVolume;}
 UPROPERTY(Config,BlueprintReadOnly) float MasterVolume=0.8f;
 UPROPERTY(Config,BlueprintReadOnly) float SfxVolume=0.8f;
 UPROPERTY(Config,BlueprintReadOnly) float UiVolume=0.8f;
};
