#pragma once
#include <random>
class Dice
{
private:
    int sides;                          // 骰子面数
    std::random_device rd;              // 随机数生成器
    std::mt19937 gen;                   // Mersenne Twister 随机数生成器
    std::uniform_int_distribution<int> dis; // 均匀分布

public:
    explicit Dice(int sides = 6);
    Dice(Dice&& other) noexcept;
    int roll();
    void setSides(int newSides);
    int getSides() const;
};
