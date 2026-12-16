#include "BIAPlayerController.h"
void ABIAPlayerController::BeginPlay(){Super::BeginPlay();bShowMouseCursor=false;SetInputMode(FInputModeGameOnly());}
