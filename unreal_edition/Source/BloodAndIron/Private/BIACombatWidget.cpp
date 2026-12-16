#include "BIACombatWidget.h"
#include "BIACombatComponent.h"
void UBIACombatWidget::BindCombat(UBIACombatComponent*C){CombatComponent=C;}
void UBIACombatWidget::OnStrikePressed(){if(CombatComponent)CombatComponent->PerformAction(EBIAction::Strike);}
void UBIACombatWidget::OnGuardPressed(){if(CombatComponent)CombatComponent->PerformAction(EBIAction::Guard);}
void UBIACombatWidget::OnReadCounterPressed(){if(CombatComponent)CombatComponent->PerformAction(EBIAction::ReadCounter);}
void UBIACombatWidget::OnSwapWeaponPressed(){if(CombatComponent)CombatComponent->PerformAction(EBIAction::SwapWeapon);}
void UBIACombatWidget::OnRetreatPressed(){if(CombatComponent)CombatComponent->PerformAction(EBIAction::Retreat);}
FString UBIACombatWidget::GetFighterSummary()const{return CombatComponent?FString::Printf(TEXT("%s | Tier %d | Crucibles won %d"),*CombatComponent->Fighter.Name,CombatComponent->Fighter.Tier,CombatComponent->Fighter.Wins):TEXT("No fighter");}
FString UBIACombatWidget::GetCombatMessage()const{return CombatComponent?CombatComponent->Combat.LastMessage:FString();}
float UBIACombatWidget::GetArmStaminaPercent()const{return CombatComponent?CombatComponent->Fighter.ArmGuardStamina/100.f:0;}
float UBIACombatWidget::GetCoreStaminaPercent()const{return CombatComponent?CombatComponent->Fighter.CoreBreathStamina/100.f:0;}
float UBIACombatWidget::GetLegStaminaPercent()const{return CombatComponent?CombatComponent->Fighter.LegRootStamina/100.f:0;}
float UBIACombatWidget::GetOpponentStaminaPercent()const{return CombatComponent?CombatComponent->Combat.OpponentStamina/100.f:0;}
TArray<FString> UBIACombatWidget::GetUnlockedMonikers()const{return CombatComponent?CombatComponent->Fighter.EmergentMonikers:TArray<FString>();}
