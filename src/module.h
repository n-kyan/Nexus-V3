#pragma once
#include "command_registry.h"

#include <string>
#include <vector>

class IModule {
    public:
        virtual ~IModule() = default;
        virtual const char* Name() const = 0;
        virtual void Draw() = 0;

        // Receives the args from the command that activated this module
        // (e.g. `/notes #school` -> {"#school"}). Default no-op so modules
        // that don't need args (like HomeModule) can ignore it.
        virtual void SetContext(const std::vector<std::string>& args) {}
};