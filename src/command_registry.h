#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <functional>

using CommandHandler = std::function<void(const std::vector<std::string>& args)>;

class CommandRegistry {
    public:
        void InsertCommand(const std::string& name, CommandHandler handler) {
            handlers_[name] = std::move(handler);
        }

        bool Execute(const std::string name, const std::vector<std::string>& args) {
                auto it = handlers_.find(name);
                if (it == handlers_.end()) return false;
                it->second(args);
                return true;
        }
    
    private:
        std::unordered_map<std::string, CommandHandler> handlers_;
};