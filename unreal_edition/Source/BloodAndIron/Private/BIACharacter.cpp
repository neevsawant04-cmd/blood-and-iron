#include "BIACharacter.h"
#include "BIACombatComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
ABIACharacter::ABIACharacter(){PrimaryActorTick.bCanEverTick=false;CombatComponent=CreateDefaultSubobject<UBIACombatComponent>(TEXT("CombatComponent"));GetCharacterMovement()->MaxWalkSpeed=WalkSpeed;}
void ABIACharacter::BeginPlay(){Super::BeginPlay();if(APlayerController* PC=Cast<APlayerController>(GetController())){EnableInput(PC);if(InputComponent){InputComponent->BindAction(TEXT("CombatStrike"),IE_Pressed,CombatComponent.Get(),&UBIACombatComponent::PerformAction).bExecuteWhenPaused=false;InputComponent->BindAction(TEXT("CombatGuard"),IE_Pressed,CombatComponent.Get(),&UBIACombatComponent::PerformAction);}}}
