#include "BIACharacter.h"
#include "BIACombatComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/Controller.h"
ABIACharacter::ABIACharacter(){PrimaryActorTick.bCanEverTick=false;CombatComponent=CreateDefaultSubobject<UBIACombatComponent>(TEXT("CombatComponent"));GetCharacterMovement()->MaxWalkSpeed=WalkSpeed;}
void ABIACharacter::SetupPlayerInputComponent(UInputComponent* Input){Super::SetupPlayerInputComponent(Input);check(Input);Input->BindAxis(TEXT("MoveForward"),this,&ABIACharacter::MoveForward);Input->BindAxis(TEXT("MoveRight"),this,&ABIACharacter::MoveRight);Input->BindAction(TEXT("CombatStrike"),IE_Pressed,this,&ABIACharacter::PerformStrike);Input->BindAction(TEXT("CombatGuard"),IE_Pressed,this,&ABIACharacter::PerformGuard);Input->BindAction(TEXT("CombatReadCounter"),IE_Pressed,this,&ABIACharacter::PerformReadCounter);Input->BindAction(TEXT("CombatSwapWeapon"),IE_Pressed,this,&ABIACharacter::PerformWeaponSwap);Input->BindAction(TEXT("CombatRetreat"),IE_Pressed,this,&ABIACharacter::PerformRetreat);}
void ABIACharacter::MoveForward(float Value){if(Controller&&Value!=0)AddMovementInput(FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::X),Value);}
void ABIACharacter::MoveRight(float Value){if(Controller&&Value!=0)AddMovementInput(FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::Y),Value);}
void ABIACharacter::PerformStrike(){CombatComponent->PerformAction(EBIAction::Strike);}
void ABIACharacter::PerformGuard(){CombatComponent->PerformAction(EBIAction::Guard);}
void ABIACharacter::PerformReadCounter(){CombatComponent->PerformAction(EBIAction::ReadCounter);}
void ABIACharacter::PerformWeaponSwap(){CombatComponent->PerformAction(EBIAction::SwapWeapon);}
void ABIACharacter::PerformRetreat(){CombatComponent->PerformAction(EBIAction::Retreat);}
