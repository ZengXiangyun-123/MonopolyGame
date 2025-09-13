#pragma once
#include <SFML/System/Vector2.hpp>
#include <vector>
#include <string>
#include <memory>
#include "Item.h"
#include "PlayerStates.h"
class Game;
class Map;
class Tile;
class Player
{
public:
    Player(int ind,
        const std::wstring& playerName,
        sf::Vector2i startPos, Game& _game,
        int initialMoney = 10000, int maxSta = 3);

    int                                 getIndex()            const { return index; }
    std::wstring                        getName()             const { return name; }
    int                                 getMoney()            const { return money; }
    sf::Vector2i                        getPosition()         const { return position; }
    int                                 getStamina()          const { return stamina; }
    const std::vector<sf::Vector2i>&    getPlannedRoute()     const { return plannedRoute; }
	const std::vector<ItemType>&        getItems()            const { return items; }
	const std::vector<LicenseType>&     getLicenses()         const { return licenses; }
	PlayerStateType                     getStateType()        const { return stateType; }
    const std::vector<sf::Vector2i>&    getOwnedTiles()       const { return ownedTiles; }
	int                                 getStartLevel()       const { return startLevel; }
	int                                 getRemainingTurns()   const { return remainingTurns; }
    AmusementTicket&                    getAmusementTicket()        { return amusementTicket; }
    PlayerState&                        getState()                  { return *currentState; }
    void setMoney(int amount);
    void setPosition(sf::Vector2i pos) { position = pos; }
    void setState(PlayerStateType sta);
    void setStamina(int sta) { stamina = std::min(sta, maxStamina); }
	void setStartLevel(int level) { startLevel = level; }
	void setRemainingTurns(int turns) { remainingTurns = turns; }
    void addTileToRoute(sf::Vector2i tilePos);
    void startRoutePlanning();
    void completeRoutePlanning();
    void cancelRoutePlanning();
	void addMoney(int amount) { money += amount; }
    void addTile(Tile& tile);
	void addRoadToTile(Tile& tile);
    void addRailwayToTile(Tile& tile);
    void addItem(ItemType item);
    void addLicense(LicenseType license);
    void addStartDeposit(int income);
    bool consumeLicense(LicenseType license);
    bool consumeItem(ItemType item);
	void payToPlayer(Player& other, int amount, bool applyTax);
    void payToGovernment(int amount);
	void payToOwner(int amount, int ownerIndex);
	void withdrawStartDeposit() { money += startDeposit; startDeposit = 0; }
    bool moveAlongRoute(int diceIndex, Map& map);
    bool hasRoute() const;
	bool hasItem(ItemType item) const;
    bool hasLicense(LicenseType license) const;
private:
    Game& game;
    const int                    index;
    std::wstring                 name;
    int                          money;
    sf::Vector2i                 position;
    std::vector<sf::Vector2i>    ownedTiles;
    std::vector<sf::Vector2i>    plannedRoute;
    std::vector<ItemType>        items;
    std::vector<LicenseType>     licenses;
	PlayerStateType		         stateType; // 玩家状态
    std::unique_ptr<PlayerState> currentState;
    int                          routeIndex; //走到路线的第几格
    int                          stamina;
    int                          startDeposit;
	int                          startLevel; // 起点建筑等级
	int                          remainingTurns = 0; // 游玩游乐类建筑时剩余的回合数
    const int                    maxStamina;
    AmusementTicket              amusementTicket;
};
