#include "BIASettings.h"
#include "Scalability.h"
#include "Engine/Engine.h"
void UBIASettings::ApplyGraphicsPreset(EBIGraphicsPreset Preset){int32 Quality=2;switch(Preset){case EBIGraphicsPreset::Low:Quality=0;break;case EBIGraphicsPreset::Medium:Quality=1;break;case EBIGraphicsPreset::High:Quality=2;break;case EBIGraphicsPreset::Ultra:Quality=3;break;}Scalability::FQualityLevels Levels;Levels.SetFromSingleQualityLevel(Quality);Scalability::SetQualityLevels(Levels);SetOverallScalabilityLevel(Quality);ApplySettings(false);SaveSettings();}
void UBIASettings::SetResolutionScalePercent(float Percent){SetResolutionScaleValueEx(FMath::Clamp(Percent,50.f,150.f));ApplySettings(false);SaveSettings();}
void UBIASettings::SetMasterVolume(float Volume){MasterVolume=FMath::Clamp(Volume,0.f,1.f);SaveConfig();}
