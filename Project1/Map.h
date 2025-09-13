#pragma once
#include "Tile.h"
#include <vector>
class Map
{
private:
    std::vector<std::vector<Tile>> tiles;
    const int size;
    std::vector<sf::Vector2i> startPosition;
    void generateMap(int playercount);
public:
    Map(int playercount);
    std::vector<sf::Vector2i> getNeighbors(sf::Vector2i pos) const;
    sf::Vector2i getStartPosition(int playerIndex) const;
    Tile& getTile(int row, int col);
    Tile& getTile(sf::Vector2i pos);
    void resetAllTileState();
	int getSize() const { return size; }
};