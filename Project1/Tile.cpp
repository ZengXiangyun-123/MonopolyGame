#include "Tile.h"
#include "GameConfig.h"
using sf::Vector2i;
Tile::Tile(RoadType road, RailwayType railway, sf::Vector2i pos, int price)
    : roadType(road), railwayType(railway),
      position(pos), price(price)
{
    for (int i = 0; i < 3; ++i) {
        buildings.emplace_back(GameConfig::createBuilding(BuildingType::EMPTY));
    }
}
Building& Tile::getBuilding(int level) {
    if (level < 0 || level >= buildings.size()) {
        throw std::out_of_range("Building level out of range");
    }
    return *buildings[level];
}
RoadType Tile::getRoadType() const { return roadType; }
RailwayType Tile::getRailwayType() const { return railwayType; }
Vector2i Tile::getPosition() const { return position; }
int Tile::getPrice() const { return price; }
TileState Tile::getTileState() const { return state; }
void Tile::setBuildingType(int level, BuildingType type) {
    if (level < 0 || level >= buildings.size()) {
        throw std::out_of_range("Building level out of range");
    }
    price -= buildings[level]->getCost();
    buildings[level] = GameConfig::createBuilding(type); // 直接赋值 unique_ptr
	price += GameConfig::getInstance("config/game_config.json", "config/game_texts.json").getBuildingConfig(type).defaultCost; // 更新价格
}
void Tile::setRoadType(RoadType type)
{
    roadType = type; 
	price += GameConfig::getInstance("config/game_config.json", "config/game_texts.json").getRoadCost(type); // 更新价格
}
void Tile::setRailwayType(RailwayType type)
{
    railwayType = type;
	price += GameConfig::getInstance("config/game_config.json", "config/game_texts.json").getRailwayCost(type); // 更新价格
}
void Tile::setPosition(sf::Vector2i pos) { position = pos; }
void Tile::setPrice(int p) { price = p; }
void Tile::setTileState(TileState tileState) { state = tileState; }
int Tile::matchBuildingLevel() const {
	int level = 0;
    for (level = 0; level < 3; ++level)
    {
        if (buildings[level]->getType() == BuildingType::EMPTY)break;
    }
    return level;
}