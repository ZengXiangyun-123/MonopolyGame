#include "ButtonFactory.h"
#include "Game.h"
std::unordered_map<std::string, std::function<std::unique_ptr<IButtonBehavior>()>> ButtonFactory::registry;
std::unique_ptr<IButtonBehavior> ButtonFactory::create(const std::string& key) {
    auto it = registry.find(key);
    if (it != registry.end()) {
        return it->second();
    }
    throw std::runtime_error("Button type not registered: " + key);
}
