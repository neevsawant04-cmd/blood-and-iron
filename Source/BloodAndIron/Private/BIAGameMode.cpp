#include "BIAGameMode.h"
#include "BIACharacter.h"
#include "BIAHUD.h"
#include "BIAWorldScenery.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/SkyLight.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"

ABIAGameMode::ABIAGameMode()
{
    DefaultPawnClass = ABIACharacter::StaticClass();
    HUDClass = ABIAHUD::StaticClass();
}

AActor* ABIAGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
    if (!IsValid(Start))
        Start = GetWorld()->SpawnActor<APlayerStart>(FVector(-1000, 0, 110), FRotator(0, 0, 0));
    return Start;
}

void ABIAGameMode::BeginPlay()
{
    Super::BeginPlay();
    UWorld* World = GetWorld();
    World->SpawnActor<ABIAWorldScenery>(FVector::ZeroVector, FRotator::ZeroRotator);

    ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(FVector(0, 0, 3000), FRotator(-38, -32, 0));
    if (Sun)
    {
        auto* Light = Cast<UDirectionalLightComponent>(Sun->GetLightComponent());
        Light->SetMobility(EComponentMobility::Movable);
        Light->SetAtmosphereSunLight(true);
        Light->SetLightColor(FLinearColor(1.f, .84f, .64f));
        Light->SetIntensity(45000.f);
    }
    ASkyLight* Sky = World->SpawnActor<ASkyLight>();
    if (Sky)
    {
        Sky->GetLightComponent()->SetMobility(EComponentMobility::Movable);
        Sky->GetLightComponent()->SetRealTimeCapture(true);
        Sky->GetLightComponent()->SetIntensity(1.2f);
    }
    AExponentialHeightFog* Fog = World->SpawnActor<AExponentialHeightFog>();
    if (Fog)
    {
        Fog->GetComponent()->SetFogDensity(.008f);
        Fog->GetComponent()->SetFogInscatteringColor(FLinearColor(.55f, .66f, .72f));
    }
    const FTransform PartnerTransform(FRotator(0, 180, 0), FVector(1500, 0, 110));
    ABIACharacter* Partner = World->SpawnActorDeferred<ABIACharacter>(ABIACharacter::StaticClass(), PartnerTransform);
    if (Partner)
    {
        Partner->bTrainingPartner = true;
        Partner->FinishSpawning(PartnerTransform);
    }
}
