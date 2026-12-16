#include "BIAGameMode.h"
#include "BIACharacter.h"
#include "BIAPlayerController.h"
ABIAGameMode::ABIAGameMode(){DefaultPawnClass=ABIACharacter::StaticClass();PlayerControllerClass=ABIAPlayerController::StaticClass();}
