#include "BIACharacter.h"
#include "BIACombatComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
ABIACharacter::ABIACharacter(){PrimaryActorTick.bCanEverTick=false;CombatComponent=CreateDefaultSubobject<UBIACombatComponent>(TEXT("CombatComponent"));GetCharacterMovement()->MaxWalkSpeed=WalkSpeed;}
void ABIACharacter::BeginPlay(){Super::BeginPlay();}
