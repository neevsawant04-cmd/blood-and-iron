#include "BIAHUD.h"
#include "BIACharacter.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"

void ABIAHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas || !PlayerOwner) return;
    ABIACharacter* Character = Cast<ABIACharacter>(PlayerOwner->GetPawn());
    if (!Character) return;
    const FLinearColor Gold(.92f, .69f, .30f);
    const FLinearColor White(.91f, .89f, .82f);
    const FLinearColor Back(.025f, .035f, .04f, .85f);
    const float Scale = FMath::Clamp(Canvas->SizeX / 1600.f, .75f, 1.5f);
    DrawRect(Back, 18 * Scale, 18 * Scale, 360 * Scale, 150 * Scale);
    DrawText(TEXT("BLOOD & IRON"), Gold, 32 * Scale, 28 * Scale, UEngine::GetMediumFont(), 1.15f * Scale);
    const BaiState& S = Character->GetSimulation();
    const float Values[] = { Character->GetMovementEnergy(), (float)S.player_arm, (float)S.player_core, (float)S.player_leg };
    const TCHAR* Labels[] = { TEXT("Movement"), TEXT("Arm"), TEXT("Core"), TEXT("Leg") };
    for (int32 I = 0; I < 4; ++I)
    {
        const float Y = (59 + I * 24) * Scale;
        DrawText(Labels[I], White, 32 * Scale, Y, UEngine::GetSmallFont(), Scale);
        DrawRect(FLinearColor(.12f, .14f, .15f), 125 * Scale, Y + 3 * Scale, 230 * Scale, 11 * Scale);
        DrawRect(Gold, 125 * Scale, Y + 3 * Scale, 230 * Scale * Values[I] / 100.f, 11 * Scale);
    }
    DrawRect(Back, 18 * Scale, Canvas->SizeY - 70 * Scale, 690 * Scale, 52 * Scale);
    DrawText(TEXT("WASD Move   |   Mouse Look   |   Shift Sprint   |   Space Dodge   |   E / Q / R Practice"),
        White, 30 * Scale, Canvas->SizeY - 64 * Scale, UEngine::GetSmallFont(), Scale);
    DrawText(Character->GetMessage(), Gold, 30 * Scale, Canvas->SizeY - 43 * Scale, UEngine::GetSmallFont(), Scale);
}
