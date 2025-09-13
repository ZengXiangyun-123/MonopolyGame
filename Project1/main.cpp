#include "Game.h"
int main() {
    try {
        Game game(2);
        game.run();
    }
    catch (const std::exception& e) {
        std::cerr << "´íÎó: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}