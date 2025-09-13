#include "Player.h"
#include <iostream>
#include "Map.h"
#include "GameConfig.h"
#include "PlayerStates.h"
#include "Game.h"
using std::cout;
using std::endl;
using std::wstring;
using std::shared_ptr;
using sf::Vector2i;
Player::Player(int ind, const wstring& playerName, Vector2i startPos, Game& _game, int initialMoney, int maxSta)
    : index(ind), name(playerName), money(initialMoney), position(startPos), game(_game),
	stateType(PlayerStateType::IDLE), routeIndex(0), maxStamina(maxSta), stamina(maxSta), startDeposit(0), startLevel(0)
{
    currentState = std::make_unique<IdleState>();
}
void Player::setMoney(int amount) {
    money = amount;
    if (money > 0 && stateType == PlayerStateType::BANKRUPT) {
        setState(PlayerStateType::IDLE); // 恢复正常状态
        cout << "玩家 " << index << " 已脱离破产状态，恢复为正常状态。" << endl;
    }
}

void Player::setState(PlayerStateType state) {
    if (currentState)
    currentState->exit(game);
    switch (state)
    {
    case PlayerStateType::IDLE:
        currentState = std::make_unique<IdleState>(); break;
    case PlayerStateType::MOVING:
        currentState = std::make_unique<MovingState>(); break;
    case PlayerStateType::PLANNING_ROUTE:
        currentState = std::make_unique<PlanningRouteState>(); break;
    case PlayerStateType::INTERACTING_WITH_TILE:
        currentState = std::make_unique<InteractingWithTileState>(); break;
	case PlayerStateType::INTERACTING_WITH_BUILDING:
		currentState = std::make_unique<InteractingWithBuildingState>(); break;
	case PlayerStateType::CONSTRUCTING_BUILDING:
		currentState = std::make_unique<ConstructingBuildingState>(); break;
    case PlayerStateType::STAYING:
        currentState = std::make_unique<StayingState>(); break;
    case PlayerStateType::BANKRUPT:
        currentState = std::make_unique<BankruptState>(); break;
    case PlayerStateType::VOTING:
		currentState = std::make_unique<VotingState>(); break;
    default: currentState = std::make_unique<IdleState>();
    }
    if (currentState)
    {
        std::cout << "玩家 " << index << " 状态切换到 " << static_cast<int>(state) << std::endl;
        currentState->enter(game);
    }
    stateType = state;
}
void Player::startRoutePlanning()
{
    plannedRoute.clear();
    plannedRoute.push_back(position);
    setState(PlayerStateType::PLANNING_ROUTE);
}
void Player::addTileToRoute(Vector2i tilePos)
{
	Map& map = game.getMap();
    if (!plannedRoute.empty())
    {
        Vector2i lastPos = plannedRoute.back();
        int dcol = abs(tilePos.x - lastPos.x);
        int drow = abs(tilePos.y - lastPos.y);

        // 只允许水平或垂直相邻（不允许对角线）
        if (!((dcol == 1 && drow == 0) || (dcol == 0 && drow == 1)))
        {
            cout << "只能选择相邻的地块("
                << lastPos.x << "," << lastPos.y << ") -> ("
                << tilePos.x << "," << tilePos.y << ")" << endl;
            return;
        }
    }
    if (tilePos == getPosition())
    {
        for (const auto& pos : plannedRoute)
        {
            if (pos == map.getStartPosition(getIndex()))
            {
                completeRoutePlanning();
                cout << "完成路线规划" << endl;
            }
        }
    }
    // 检查是否重复
    for (const auto& pos : plannedRoute)
    {
        if (pos == tilePos)
        {
            cout << "该地块已在路线中" << endl;
            return;
        }
    }

    plannedRoute.push_back(tilePos);
    cout << "添加地块: (" << tilePos.x << "," << tilePos.y << ")" << endl;
}
void Player::completeRoutePlanning()
{
    Map& map = game.getMap();
    if (plannedRoute.size() > 1)
    {
        cout << "路线规划完成，共" << plannedRoute.size() << "个地块" << endl;
    }
    setState(PlayerStateType::IDLE);
    map.resetAllTileState();
}
void Player::cancelRoutePlanning()
{
    Map& map = game.getMap();
    plannedRoute.clear();
    setState(PlayerStateType::IDLE);
    map.resetAllTileState();
}
void Player::addTile(Tile& tile)
{
    if (tile.getBuilding(0).getType() == BuildingType::START && tile.getOwner() != -1)
    {
        cout << "无法购买起点地块!" << endl;
		return;
	}
    if (tile.getBuilding(0).getType() == BuildingType::GOVERNMENT)
    {
        cout << "无法购买市政府地块!" << endl;
        return;
    }
	ownedTiles.push_back(tile.getPosition());
	tile.setOwner(index); // 设置地块所有者为当前玩家
    if (tile.getBuilding(0).getType() != BuildingType::START)
		payToGovernment(tile.getPrice());
	setState(PlayerStateType::IDLE); // 购买后回到空闲状态
}
void Player::addRoadToTile(Tile& tile)
{
    switch (tile.getRoadType())
    {
    case RoadType::EMPTY: {
        auto cost = GameConfig::getInstance("config/game_config.json", "config/game_texts.json").getRoadCost(RoadType::HIGHWAY); // 假设添加的是高速公路
        if (getMoney() >= cost)
        {
            tile.setRoadType(RoadType::HIGHWAY); // 假设添加的是高速公路
            money -= cost;
            cout << "已成功添加公路到地块: (" << tile.getPosition().x << "," << tile.getPosition().y << ")" << endl;
        }
        else
        {
            cout << "金钱不足，无法添加公路" << endl;
            return;
        }
        break;
    }
    case RoadType::HIGHWAY: {
        auto cost = GameConfig::getInstance("config/game_config.json", "config/game_texts.json").getRoadCost(RoadType::MOTORWAY); // 假设升级为高速公路
        if (getMoney() >= cost)
        {
            tile.setRoadType(RoadType::MOTORWAY); // 升级为高速公路
            money -= cost;
            cout << "已成功升级公路到地块: (" << tile.getPosition().x << "," << tile.getPosition().y << ")" << endl;
        }
        else
        {
            cout << "金钱不足，无法升级公路" << endl;
            return;
        }
        break;
    }
        case RoadType::MOTORWAY:
            cout << "该地块已有高速公路，无法添加" << endl;
            return;
        default:
            cout << "未知的公路类型，无法添加" << endl;
			return;
    }
	setState(PlayerStateType::IDLE); // 添加或升级道路后回到空闲状态
}
void Player::addRailwayToTile(Tile& tile)
{
    switch (tile.getRailwayType())
    {
    case RailwayType::EMPTY: {
        auto cost = GameConfig::getInstance("config/game_config.json", "config/game_texts.json").getRailwayCost(RailwayType::RAILWAY); // 假设添加的是铁路
        if (getMoney() >= cost)
        {
            tile.setRailwayType(RailwayType::RAILWAY); // 假设添加的是铁路
            money -= cost;
            cout << "已成功添加铁路到地块: (" << tile.getPosition().x << "," << tile.getPosition().y << ")" << endl;
        }
        else
        {
            cout << "金钱不足，无法添加铁路" << endl;
            return;
        }
        break;
    }
    case RailwayType::RAILWAY:{
        auto cost = GameConfig::getInstance("config/game_config.json", "config/game_texts.json").getRailwayCost(RailwayType::HIGH_SPEED_RAILWAY); // 假设升级为高速铁路
        if (getMoney() >= cost)
        {
            tile.setRailwayType(RailwayType::HIGH_SPEED_RAILWAY); // 升级为高速铁路
            money -= cost;
            cout << "已成功升级铁路到地块: (" << tile.getPosition().x << "," << tile.getPosition().y << ")" << endl;
        }
        else
        {
            cout << "金钱不足，无法升级铁路" << endl;
            return;
        }
        break;
    }
        case RailwayType::HIGH_SPEED_RAILWAY:
            cout << "该地块已有高速铁路，无法添加" << endl;
            return;
        default:
			cout << "未知的铁路类型，无法添加" << endl;
            return;
	}
    setState(PlayerStateType::IDLE); // 添加或升级铁路后回到空闲状态
}
void Player::addItem(ItemType item) {
    items.push_back(item);
}
void Player::addLicense(LicenseType license) {
    licenses.push_back(license);
}
void Player::addStartDeposit(int income)
{
	startDeposit += income;
}
bool Player::consumeLicense(LicenseType license)
{
	if (license == LicenseType::EMPTY) return true; // 无需许可证
    auto it = std::find(licenses.begin(), licenses.end(), license);
    if (it != licenses.end())
    {
        licenses.erase(it);
        return true;
    }
    return false;
}
bool Player::consumeItem(ItemType item)
{
    auto it = std::find(items.begin(), items.end(), item);
    if (it != items.end())
    {
        items.erase(it);
        return true;
    }
    return false;
}
void Player::payToPlayer(Player& other, int amount, bool applyTax)
{
	setMoney(getMoney() - amount);
    if (applyTax) {
		game.getGovernment().collectTax(amount);
    }
	other.setMoney(other.getMoney() + amount);
}
void Player::payToGovernment(int amount)
{
	Government& government = game.getGovernment();
    setMoney(getMoney() - amount);
    government.setMoney(amount + government.getMoney());
}
void Player::payToOwner(int amount, int ownerIndex)
{
    if (ownerIndex == -1) payToGovernment(amount);
    else payToPlayer(game.getPlayer(ownerIndex), amount, ownerIndex != index);
}
bool Player::moveAlongRoute(int diceIndex, Map& map)
{
    if (plannedRoute.empty()) return false;
    int nextIndex = (routeIndex + 1) % int(plannedRoute.size());
    Vector2i nextPos = plannedRoute[nextIndex];
    Tile& nextTile = map.getTile(nextPos);
    bool canMove = false;
    switch (diceIndex)
    {
    case 0:
        canMove = true; // 默认允许移动
        break;
    case 1:
        canMove = (nextTile.getRoadType() == RoadType::HIGHWAY || nextTile.getRoadType() == RoadType::MOTORWAY);
        break;
    case 2:
        canMove = (nextTile.getRoadType() == RoadType::MOTORWAY);
        break;
    case 3:
        canMove = (nextTile.getRailwayType() == RailwayType::RAILWAY || nextTile.getRailwayType() == RailwayType::HIGH_SPEED_RAILWAY);
        break;
    case 4:
        canMove = (nextTile.getRailwayType() == RailwayType::HIGH_SPEED_RAILWAY);
        break;
    default:
        canMove = false;
        break;
    }
    if (canMove)
    {
        routeIndex = nextIndex;
        position = nextPos;
        cout << "移动到位置: (" << position.x << "," << position.y << ")" << endl;
        if (diceIndex)
            return true;
        else return false;
    }
    else
    {
        cout << "该地块无法通过当前骰子类型移动" << endl;
        return false;
    }
}
bool Player::hasRoute() const
{
    return !plannedRoute.empty();
}
bool Player::hasItem(ItemType item) const
{
    return std::find(items.begin(), items.end(), item) != items.end();
}
bool Player::hasLicense(LicenseType license) const {
	if (license == LicenseType::EMPTY) return true; // 无需许可证
    return std::find(licenses.begin(), licenses.end(), license) != licenses.end();
}
