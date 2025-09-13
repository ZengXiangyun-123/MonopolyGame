#include "Map.h"
#include <iostream>
#include "GameConfig.h"
using namespace std;
using namespace sf;

void Map::generateMap(int playerCount)
{
    for (int row = 0; row < size; ++row)
    {
        for (int col = 0; col < size; ++col)
        {
            Tile& tile = tiles[row][col];
			int distanceFromCenter = abs(row - size / 2) + abs(col - size / 2);
			tile.setPrice(500 - distanceFromCenter * 10); // 设置价格，距离中心越远价格越低
            if (row <= size - playerCount - 1 && col <= size - playerCount - 1 && row >= playerCount && col >= playerCount)
            {
                if (row == playerCount || col == playerCount || row == size / 2 || col == size / 2 || row == size - playerCount - 1 || col == size - playerCount - 1)
                {
                    tiles[row][col].setRoadType(RoadType::HIGHWAY); // 设置公路
                }
            }
            if (row == playerCount && col == playerCount)
            {
				tiles[row][col].setBuildingType(0, BuildingType::START); // 起点
                startPosition.push_back(Vector2i(col, row)); // 记录起点位置
				cout << "Generated start position at: (" << col << ", " << row << ")" << endl;
                continue;
            }
            if (row == size - playerCount - 1 && col == size - playerCount - 1)
            {
                tiles[row][col].setBuildingType(0, BuildingType::START); // 起点
                startPosition.push_back(Vector2i(col, row)); // 记录起点位置
				cout << "Generated start position at: (" << col << ", " << row << ")" << endl;
                continue;
            }
            if (playerCount == 4)
            {
                if (row == size - playerCount - 1 && col == playerCount)
                {
                    tiles[row][col].setBuildingType(0, BuildingType::START); // 起点
                    startPosition.push_back(Vector2i(col, row)); // 记录起点位置
                    cout << "Generated start position at: (" << col << ", " << row << ")" << endl;
                    continue;
                }
                if (row == playerCount && col == size - playerCount - 1)
                {
                    tiles[row][col].setBuildingType(0, BuildingType::START); // 起点
                    startPosition.push_back(Vector2i(col, row)); // 记录起点位置
                    cout << "Generated start position at: (" << col << ", " << row << ")" << endl;
                    continue;
                }
            }
            if (row == size / 2 && col == size / 2)
            {
                tiles[row][col].setBuildingType(0, BuildingType::GOVERNMENT); // 市政府
                cout << "Generated government at: (" << col << ", " << row << ")" << endl;
                continue;
            }
        }
    }
}
Map::Map(int playercount) : size(GameConfig::getMapSize(playercount))
{
    for (int row = 0; row < size; ++row)
    {
        tiles.emplace_back();
        for (int col = 0; col < size; ++col)
        {
            tiles[row].emplace_back(RoadType::EMPTY, RailwayType::EMPTY, Vector2i(col, row), 0);
        }
    }

    generateMap(playercount);
}
// 获取相邻地块坐标
vector<Vector2i> Map::getNeighbors(Vector2i pos) const
{
    vector<Vector2i> neighbors;
    const int col = pos.x;
    const int row = pos.y;

    if (col > 0) neighbors.push_back(Vector2i(col - 1, row));
    if (col < size - 1) neighbors.push_back(Vector2i(col + 1, row));
    if (row > 0) neighbors.push_back(Vector2i(col, row - 1));
    if (row < size - 1) neighbors.push_back(Vector2i(col, row + 1));

    return neighbors;
}
// 获取指定玩家的起点位置
Vector2i Map::getStartPosition(int playerIndex) const { return startPosition[playerIndex]; }
// 获取指定位置的地块（行、列）
Tile& Map::getTile(int row, int col)
{
    if (col >= 0 && col < size && row >= 0 && row < size)
        return tiles[row][col];
	cout << "Tile index out of range: (" << col << ", " << row << ")" << endl;
    throw out_of_range("Tile index out of range");
}

// 获取指定坐标的地块
Tile& Map::getTile(Vector2i pos)
{
    return getTile(pos.y, pos.x);
}

// 重置所有地块的路线和选中状态
void Map::resetAllTileState()
{
    for (int row = 0; row < size; ++row)
    {
        for (int col = 0; col < size; ++col)
        {
            tiles[row][col].setTileState(TileState::NORMAL);
        }
    }
}