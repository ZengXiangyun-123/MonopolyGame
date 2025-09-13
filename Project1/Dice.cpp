#include "Dice.h"

Dice::Dice(int sides)
    : sides(sides), gen(rd()), dis(1, sides) {
}

Dice::Dice(Dice&& other) noexcept
    : sides(other.sides),
    rd(),
    gen(std::move(other.gen)),
    dis(std::move(other.dis)) {
}

int Dice::roll() {
    return dis(gen);
}

void Dice::setSides(int newSides) {
    sides = newSides;
    dis = std::uniform_int_distribution<int>(1, sides);
}

int Dice::getSides() const {
    return sides;
}
