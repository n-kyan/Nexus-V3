#pragma once
#include <algorithm>
#include <memory>
#include <string>
#include <vector>
#include "module.h"

class ScreenManager {
public:
    void AddModule(std::unique_ptr<IModule> module) {
        modules_.push_back(std::move(module));
    }

    void SetActive(const std::string& name) { active_ = name; }

    IModule* GetActive() {
        for (auto& m : modules_)
            if (m->Name() == active_) return m.get();
        return nullptr;
    }

    void DrawActive() {
        if (IModule* m = GetActive()) m->Draw();
    }

private:
    std::vector<std::unique_ptr<IModule>> modules_;
    std::string active_ = "home";
};
