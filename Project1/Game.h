#pragma once
#include "Dice.h"
#include "Item.h"
#include "Map.h"
#include "Player.h"
#include "Tile.h"
#include "Government.h"
#include "Renderer.h"
#include "Button.h"
#include <map>
#include "ButtonFactory.h"
class Game
{
private:
    sf::RenderWindow window;            // 游戏窗口
    Map map;                        // 地图对象
    std::vector<Player> players;         // 玩家列表
    std::vector<Dice> dices;             // 骰子列表
    bool gameRunning;               // 游戏运行状态
    sf::Vector2i selectedTile;          // 当前选中的地块
	sf::Vector2i displayedTile;         // 鼠标悬停显示的地块
    int currentPlayerIndex = 0;     // 当前玩家索引
	int currentRound = 1;          // 当前回合数
	ProposalType currentProposalType = ProposalType::EMPTY; // 当前提案类型
	AmusementTicket builtAmusementBuildings; // 已建造的游乐设施门票
	std::unique_ptr<Renderer> renderer;                // 渲染器
    ButtonManager buttonManager;
    ButtonFactory buttonFactory;
    float tileSize = 64;
	Government government; // 市政府对象
    int proposalIndex = 0;// 提案索引从0开始
	std::function<void(sf::Vector2i)> onTileSelected = nullptr; // 地块选中回调函数
	const std::filesystem::path fontPath = "assets/fonts/Font.ttf";
    void handleTileSelection(sf::Vector2f mousePos);
    void handleMouseMovedEvents(const sf::Event::MouseMoved& e);
public:
    Game(int playerCount = 2);

    // 游戏主循环
    void run();

    // 处理所有事件
    void handleEvents();

    // 游戏状态更新
    void update(int playerIndex);

    // 渲染所有内容
    void render();

    //要什么get()什么
    Player& getCurrentPlayer() { return players[currentPlayerIndex]; }
	Player& getPlayer(int index) { return players[index]; }
    Renderer& getRenderer() { return *renderer; }
    Map& getMap() { return map; }
    ButtonManager& getButtonManager() { return buttonManager; }
    ButtonFactory& getButtonFactory() { return buttonFactory; }
    int getCurrentRound() const { return currentRound; }
    Government& getGovernment() { return government; }
    Dice& getDice(int diceIndex) { return dices[diceIndex]; }
	AmusementTicket& getBuiltAmusementBuildings() { return builtAmusementBuildings; }

    //一些set()
	void setTileCallback(std::function<void(sf::Vector2i)> callback);
    
    // 一些handle()
    void handleMoving(int diceIndex);

    //一些杂七杂八的函数
    void endTurn();
    void highlightRoute(int playerIndex);
	bool hasTileCallback() const { return onTileSelected != nullptr; }
};
