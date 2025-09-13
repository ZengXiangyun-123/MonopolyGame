#include "Game.h"
#include "GameConfig.h"
using std::cout;
using std::endl;
using std::cerr;
using std::string;
using std::to_string;
using std::wstring;
using std::to_wstring;
using std::is_same_v;
using namespace sf;
void Game::handleTileSelection(Vector2f mousePos)
{
    try {
        int tileCol = static_cast<int>(mousePos.x / tileSize);
        int tileRow = static_cast<int>(mousePos.y / tileSize);
        int mapSize = GameConfig::getMapSize(int(players.size()));

        if (tileCol >= 0 && tileCol < mapSize &&
            tileRow >= 0 && tileRow < mapSize)
        {
            Tile& tile = map.getTile(tileRow, tileCol);
            map.resetAllTileState();
            selectedTile = Vector2i(tileCol, tileRow);
            tile.setTileState(TileState::SELECTED);

            // 检查回调函数是否有效
            if (onTileSelected) {
                onTileSelected(selectedTile);
            }
            else {
                std::cout << "Warning: onTileSelected callback is null" << std::endl;
            }
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error in handleTileSelection: " << e.what() << std::endl;
    }
    catch (...) {
        std::cerr << "Unknown error in handleTileSelection" << std::endl;
    }
}
void Game::setTileCallback(std::function<void(sf::Vector2i)> callback) { onTileSelected = std::move(callback); }
void Game::handleMoving(int diceIndex)
{
    Player& currentPlayer = players[currentPlayerIndex];
    Dice& dice = dices[diceIndex]; // 获取对应的骰子
    int steps = dice.roll(); // 投掷骰子获取点数
    cout << "玩家 " << currentPlayerIndex + 1 << " 投掷出点数: " << steps << endl;
	renderer->showDiceResult(steps); // 显示骰子结果
    bool moved = true;
    int movedSteps = 0;
    currentPlayer.setStamina(currentPlayer.getStamina() - 1);
    for (int i = 0; i < steps && moved; i++)
    {
        // 尝试移动一步
        moved = currentPlayer.moveAlongRoute(diceIndex, map);
        if (moved) {
            movedSteps++;
            // 检查是否经过起点
            if (currentPlayer.getPosition() == map.getStartPosition(currentPlayer.getIndex())) {
                cout << "经过起点，获得金币" << endl;
				currentPlayer.withdrawStartDeposit(); // 提取起点存款
            }
            auto& config = GameConfig::getInstance("config/game_config.json", "config/game_texts.json");
            int income = 0;
            switch (diceIndex)
            {
            case 1: // 公路骰子
                income = config.getRoadIncome(RoadType::HIGHWAY); break;
            case 2: // 高速公路骰子
                income = config.getRoadIncome(RoadType::MOTORWAY); break;
            case 3: // 铁路骰子
                income = config.getRailwayIncome(RailwayType::RAILWAY); break;
            case 4: // 高速铁路骰子
                income = config.getRailwayIncome(RailwayType::HIGH_SPEED_RAILWAY); break;
            default:
                income = 0; // 无骰子或其他情况
                break;
            }
            int ownerIndex = map.getTile(currentPlayer.getPosition()).getOwner();
            if (ownerIndex != currentPlayerIndex) // 不是自己所有的地块
            {
                if (ownerIndex == -1)
                {
                    currentPlayer.payToGovernment(income);
                }
                else {
                    cout << "经过玩家 " << ownerIndex + 1 << " 的地块，获得收入: " << income << endl;
                    currentPlayer.payToPlayer(players[ownerIndex], income, true);
                }
            }
        }
    }

    cout << "成功移动 " << movedSteps << " 步" << endl;

    // 移动结束后处理
	currentPlayer.setState(PlayerStateType::INTERACTING_WITH_TILE);
}
void Game::highlightRoute(int playerIndex)
{
    map.resetAllTileState();
    for (const auto& pos : players[playerIndex].getPlannedRoute())
    {
        map.getTile(pos.y, pos.x).setTileState(TileState::SELECTED); // pos.x=col, pos.y=row
    }
}
Game::Game(int playerCount)
    : window(VideoMode(Vector2u(1920u, 1080u)), L"大富翁游戏"),
    map(playerCount),
    gameRunning(true),
    selectedTile(0, 0),
	displayedTile(0, 0),
    currentPlayerIndex(0),
    government(50000,0.1f)
{
    for (int playerIdx = 0; playerIdx < playerCount; ++playerIdx)
    {
        wstring name = L"玩家" + to_string(playerIdx + 1);
        players.emplace_back(playerIdx, name, map.getStartPosition(playerIdx), *this, 10000);
    }
    window.setFramerateLimit(60);
    dices.emplace_back(1);
    dices.emplace_back(6);
    dices.emplace_back(8);
    dices.emplace_back(12);
    dices.emplace_back(20);
    for (int playerIdx = 0; playerIdx < playerCount; ++playerIdx)
    {
        Vector2i startPos = map.getStartPosition(playerIdx);
        Tile& startTile = map.getTile(startPos.y, startPos.x);
        players[playerIdx].addTile(startTile);
	}
    // 初始化渲染器
    renderer = std::make_unique<Renderer>(fontPath, tileSize);
}
void Game::run()
{
    while (window.isOpen())
    {
        handleEvents();
        update(currentPlayerIndex);
        render();
    }
}
void Game::handleMouseMovedEvents(const sf::Event::MouseMoved& e)
{
    // 鼠标移动事件，可以用于显示地块信息
    Vector2f mousePos = window.mapPixelToCoords({ e.position.x, e.position.y });
    int tileCol = static_cast<int>(mousePos.x / tileSize);
    int tileRow = static_cast<int>(mousePos.y / tileSize);
    int mapSize = GameConfig::getMapSize(int(players.size()));
    if (tileCol >= 0 && tileCol < mapSize &&
        tileRow >= 0 && tileRow < mapSize)
    {
        displayedTile = Vector2i(tileCol, tileRow); // x=col, y=row
    }
}
void Game::endTurn()
{
    Player& player = players[currentPlayerIndex];
    player.setRemainingTurns(std::max(player.getRemainingTurns() - 1, 0));
    if (player.getRemainingTurns() == 0 && player.getStateType() == PlayerStateType::STAYING) player.setState(PlayerStateType::IDLE);

    player.addStartDeposit(map.getTile(map.getStartPosition(currentPlayerIndex)).getBuilding(player.getStartLevel()).getIncome());
    player.setStamina(player.getStamina() + 1);
	player.getState().exit(*this);
    currentPlayerIndex = (currentPlayerIndex + 1) % int(players.size());
    if (currentPlayerIndex == 0) currentRound++;
	players[currentPlayerIndex].getState().enter(*this);
    cout << "切换到玩家: " << (currentPlayerIndex + 1) << endl;
    map.resetAllTileState();

}

void Game::handleEvents()
{
    while (std::optional<sf::Event> event = window.pollEvent())
    {
        event->visit([this, event](auto&& e) {
            using T = std::decay_t<decltype(e)>;
            // 先让按钮处理事件
			buttonManager.handleEvent(*event, window);
            players[currentPlayerIndex].getState().handleInput(*this, event);
            if constexpr (std::is_same_v<T, sf::Event::Closed>)
                window.close();
            else if constexpr (std::is_same_v<T, sf::Event::MouseButtonPressed>)
            {
                if (e.button == sf::Mouse::Button::Left)
                {
                    sf::Vector2f mp = window.mapPixelToCoords({ e.position.x, e.position.y });
                    handleTileSelection(mp);
                }
            }
            else if constexpr (std::is_same_v<T, sf::Event::MouseMoved>)
                handleMouseMovedEvents(e);
            });
        
    }
}

void Game::update(int playerIndex)
{
    players[currentPlayerIndex].getState().update(*this);
    if (!buttonManager.hasButtons() || onTileSelected)
        buttonManager.addButton(Button(L"游戏出问题了，点此结束回合", renderer->getFont()), [this] {endTurn(); });
}
void Game::render()
{
    window.clear(sf::Color::Cyan);
    renderer->render(window, map, players, currentPlayerIndex,
        displayedTile, players[currentPlayerIndex].getStateType(),
        government, buttonManager);
    window.display();
}