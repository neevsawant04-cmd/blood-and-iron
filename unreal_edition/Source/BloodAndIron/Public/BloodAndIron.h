#pragma once
#include "Modules/ModuleManager.h"
class FBloodAndIronModule final : public FDefaultGameModuleImpl
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};
