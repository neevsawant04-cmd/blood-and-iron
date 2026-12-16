#include "BloodAndIron.h"
#include "Modules/ModuleManager.h"
#if PLATFORM_WINDOWS
extern "C" { __declspec(dllexport) unsigned long NvOptimusEnablement = 1; __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1; }
#endif
void FBloodAndIronModule::StartupModule() {}
void FBloodAndIronModule::ShutdownModule() {}
IMPLEMENT_PRIMARY_GAME_MODULE(FBloodAndIronModule, BloodAndIron, "BloodAndIron");
