#pragma once
#include <unordered_map>
#include <string>
#include <functional>
#include <memory>
#include <stdexcept>
class Player;
class Game;
class IButtonBehavior {
public:
    virtual void click(Game& game) = 0;
    virtual ~IButtonBehavior() = default;
};
class ButtonFactory {
private:
    static std::unordered_map<std::string, std::function<std::unique_ptr<IButtonBehavior>()>> registry;
public:
    template <typename T>
    static void reg(const std::string& key) {
        registry[key] = []() -> std::unique_ptr<IButtonBehavior> {
            return std::make_unique<T>();
        };
    }

    static std::unique_ptr<IButtonBehavior> create(const std::string& key);
};
#define REGISTER_BUTTON(type, name) \
    namespace { \
        struct Register_##type { \
            Register_##type() { \
                ButtonFactory::reg<type##ButtonBehavior>(name); \
            } \
        }; \
        static Register_##type _register_##type; \
    }