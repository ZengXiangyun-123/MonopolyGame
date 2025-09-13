#pragma once
#include "GameTypes.h"
#include <SFML/System/Vector2.hpp>
#include <vector>
#include "Building.h"
#include <memory>
// 地块类，表示地图上的一个地块
class Tile
{
private:
	std::vector<std::unique_ptr<Building>> buildings; // 地块上的建筑物
    RoadType roadType;
    RailwayType railwayType;
    sf::Vector2i position;
    int price;
	int ownerIndex = -1; // 地块所有者的玩家索引
	TileState state = TileState::NORMAL;
public:
    Tile(RoadType road = RoadType::EMPTY, RailwayType railway = RailwayType::EMPTY,
        sf::Vector2i pos = sf::Vector2i(0, 0), int price = 0);
	virtual ~Tile() = default;
    Tile(const Tile&) = delete;
    Tile& operator=(const Tile&) = delete;
    Tile(Tile&&) noexcept = default;
    Tile& operator=(Tile&&) noexcept = default;
    Building& getBuilding(int level);
    RoadType getRoadType() const;
    RailwayType getRailwayType() const;
    sf::Vector2i getPosition() const;
    int getPrice() const;
	int getOwner() const { return ownerIndex; }
    TileState getTileState() const;
    void setBuildingType(int level, BuildingType type);
    void setRoadType(RoadType type);
    void setRailwayType(RailwayType type);
    void setPosition(sf::Vector2i pos);
    void setPrice(int p);
    void setTileState(TileState tileState);
	void setOwner(int index) { ownerIndex = index; }
    int matchBuildingLevel() const;
};