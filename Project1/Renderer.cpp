#include "Renderer.h"
#include "GameConfig.h"
#include <sstream>
#include "Government.h"
#include "Button.h"
Renderer::Renderer(const std::filesystem::path& fontPath, float size)
    : txtBuildings(font, L"", 20),
      txtControls(font, L"", 20),
      txtTileInfo(font, L"", 20),
	txtPlayerInfo(font, L"", 24),
	txtDiceResult(font, L"", 20),
	txtProposal(font, L"", 20),
    txtGovernment(font, L"", 20),
    txtGameInfo(font, L"", 20),
	txtAmusementTicket(font, L"", 20),
    tileSize(size)
{
    if (!font.openFromFile(fontPath.string()))
        throw std::runtime_error("Cannot load font");

    // 预置文本
    auto setup = [&](sf::Text& t, const sf::Color& c, sf::Vector2f pos) {
        t.setFillColor(c);
        t.setPosition(pos);
        };
    setup(txtBuildings, sf::Color::Black, { 800.f, 550.f });
    setup(txtControls, sf::Color::Black, { 800.f,  20.f });
    setup(txtTileInfo, sf::Color::Magenta, { 800.f, 200.f });
    setup(txtPlayerInfo, sf::Color::Black, { 800.f, 800.f });
	setup(txtDiceResult, sf::Color::Black, { 800.f,  400.f });
    setup(txtProposal, sf::Color::Black, { 800.f,  600.f });
    setup(txtGovernment, sf::Color::Black, { 800.f, 450.f });
    setup(txtGameInfo, sf::Color::Black, { 1200.f, 60.f });
	setup(txtAmusementTicket, sf::Color::Black, { 800.f, 300.f });
}

void Renderer::initViews(const sf::Vector2u& windowSize)
{
    // 地图视图：左上角为原点，覆盖整个窗口
    mapView = sf::View(sf::FloatRect(sf::Vector2f(0,0),sf::Vector2f(static_cast<float>(windowSize.x),static_cast<float>(windowSize.y))));

    // UI视图：覆盖整个窗口，使用像素坐标（左上角原点）
    uiView = sf::View(sf::FloatRect(sf::Vector2f(0, 0), sf::Vector2f(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y))));

    // 如果你还想分离道路和建筑层，可以复用 mapView
    roadView = mapView;
    buildingView = mapView;
}

void Renderer::render(sf::RenderWindow& window,
    Map& map,
    const std::vector<Player>& players,
    int currentPlayerIndex,
    const sf::Vector2i& mouseTile,
    PlayerStateType currentState,
    Government& government, ButtonManager& buttonManager)
{
    if (mapView.getSize() != sf::Vector2f(window.getSize()))
        initViews(window.getSize());
    uiPositionX = (map.getSize() + 1) * tileSize;

    // ---------- 各层 ----------
    if (showMapLayer) {
        window.setView(mapView);
        drawMap(window, map);
    }
    if (showRoadLayer) {
        window.setView(roadView);
        drawRoads(window, map);
    }
    if (showBuildingLayer) {
        window.setView(buildingView);
        drawBuildings(window, map);
        drawPlayers(window, map, players, currentPlayerIndex);
    }
    if (showUILayer) {
        window.setView(uiView);
        drawUI(window, map, players, currentPlayerIndex,
            mouseTile, currentState, government);
    }
    drawButtons(window, buttonManager);
}

// ===== 绘制实现 =====
void Renderer::drawMap(sf::RenderTarget& target, Map& map)
{
    const int size = map.getSize();
    for (int row = 0; row < size; ++row)
        for (int col = 0; col < size; ++col)
        {
            Tile& tile = map.getTile(row, col);
            sf::RectangleShape rect({ tileSize, tileSize });
            rect.setPosition(tileToPixel(row, col));
            rect.setOutlineColor(sf::Color::Black);
            rect.setOutlineThickness(1.f);

            switch (tile.getTileState()) {
            case TileState::SELECTED:
                rect.setFillColor(sf::Color(100, 250, 100)); // 绿色 - 选中
                break;
            case TileState::BLOCKED:
                rect.setFillColor(sf::Color(250, 100, 100)); // 红色 - 不可选
                break;
            default: // NORMAL
                switch (tile.getBuilding(0).getType()) {
                case BuildingType::START:
                    rect.setFillColor(sf::Color::Cyan);
                    break;
                case BuildingType::GOVERNMENT:
                    rect.setFillColor(sf::Color::Yellow);
                    break;
                default:
                    rect.setFillColor(sf::Color::White);
                    break;
                }
                break;
            }

            target.draw(rect);
        }
}

void Renderer::drawRoads(sf::RenderTarget& target, const Map& map)
{
    // 占位：日后根据 tile.getRoadType() 贴纹理
}

void Renderer::drawBuildings(sf::RenderTarget& target, const Map& map)
{
    // 占位：根据建筑类型贴纹理
}

void Renderer::drawPlayers(sf::RenderTarget& target,
    const Map& map,
    const std::vector<Player>& players,
    int currentPlayerIndex)
{
    for (std::size_t i = 0; i < players.size(); ++i)
    {
		static float playerSize = 20.f; // 玩家标记大小
        sf::CircleShape shape(playerSize);
		shape.setOutlineThickness(4.f);
        shape.setOutlineColor((i == currentPlayerIndex) ? sf::Color::White : sf::Color::Black);
        switch (i)
        {
		case 0: shape.setFillColor(sf::Color::Red); break;
		case 1: shape.setFillColor(sf::Color::Blue); break;
		case 2: shape.setFillColor(sf::Color::Green); break;
		case 3: shape.setFillColor(sf::Color::Yellow); break;
		default: shape.setFillColor(sf::Color::Magenta); break;
        }
        sf::Vector2i pos = players[i].getPosition();
        shape.setPosition(tileToPixel(pos.y, pos.x) + sf::Vector2f(tileSize / 2.f - playerSize, tileSize / 2.f - playerSize));
        target.draw(shape);
    }
}

void Renderer::drawUI(sf::RenderTarget& target,
    Map& map,
    const std::vector<Player>& players,
    int currentPlayerIndex,
    const sf::Vector2i& mouseTile,
    PlayerStateType currentState,
    const Government& government)
{
    const Player& p = players[currentPlayerIndex];
	GameConfig& config = GameConfig::getInstance("config/game_config.json", "config/game_texts.json");
    // 玩家信息
    std::wostringstream oss;
    oss << L"玩家: " << p.getName() << L"\n"
        << L"金钱: " << p.getMoney() << L"\n"
        << L"位置: (" << p.getPosition().x << L"," << p.getPosition().y << L")\n"
        << L"体力: " << p.getStamina() << L"\n"
        << L"路线长度: " << p.getPlannedRoute().size() << L"\n"
        << L"状态: " << config.playerStateToWstring(p.getStateType());
	if (p.getStateType() == PlayerStateType::STAYING)
		oss << L"\n剩余游玩时间: " << p.getRemainingTurns() << L"回合";
    txtPlayerInfo.setString(oss.str());
	txtPlayerInfo.setPosition(sf::Vector2f(uiPositionX, 800.f));
    target.draw(txtPlayerInfo);

    // 控制提示
    txtControls.setString(config.playerStateToGuide(p.getStateType()));
	txtControls.setPosition(sf::Vector2f(uiPositionX, 20.f));
    target.draw(txtControls);

    // 鼠标悬停地块
    Tile& tile = map.getTile(mouseTile.y, mouseTile.x);
    std::wostringstream tss;
    tss << L"地块信息:\n"
        << L"位置: (" << mouseTile.x << L"," << mouseTile.y << L")\n"
        << L"所有者: " << (tile.getOwner() == -1 ? L"市政府" : std::to_wstring(tile.getOwner() + 1)) << L"\n"
        << L"基础建筑: " << config.buildingTypeToWstring(tile.getBuilding(0).getType()) << L"\n"
		<< L"高层建筑: " << config.buildingTypeToWstring(tile.getBuilding(1).getType()) << L"\n"
		<< L"超高层建筑: " << config.buildingTypeToWstring(tile.getBuilding(2).getType()) << L"\n"
		<< L"公路类型: " << config.roadTypeToWstring(tile.getRoadType()) << L"\n"
		<< L"铁路类型: " << config.railwayTypeToWstring(tile.getRailwayType()) << L"\n"
        << L"价格: " << tile.getPrice();
    txtTileInfo.setString(tss.str());
	txtTileInfo.setPosition(sf::Vector2f(uiPositionX, 200.f));
    target.draw(txtTileInfo);

    // 建筑选择列表
    if (txtBuildings.getString() != L"")
    {
		txtBuildings.setPosition(sf::Vector2f(uiPositionX, 550.f));
        target.draw(txtBuildings);
    }
    if (diceResult != 0 && diceClock.getElapsedTime().asMilliseconds() < 1000) {
		std::wostringstream dss;
		dss << L"骰子点数: " << diceResult;
		txtDiceResult.setString(dss.str());
		txtDiceResult.setPosition(sf::Vector2f(uiPositionX, 400.f));
        target.draw(txtDiceResult);
    }
    else {
        diceResult = 0; // 超时后清除
    }

	// 提案信息
    if (txtProposal.getString() != L"") {
		txtProposal.setPosition(sf::Vector2f(uiPositionX + 500.f, 600.f));
        target.draw(txtProposal);
	}

    //政府信息
    // 政府状态信息
    std::wostringstream gss;
    gss << L"政府信息:\n"
        << L"资金: " << government.getMoney() << L"\n"
        << L"税率: " << static_cast<int>(government.getTaxRate() * 100) << L"%\n";
    txtGovernment.setString(gss.str());
    txtGovernment.setPosition(sf::Vector2f(uiPositionX, 450.f));
    target.draw(txtGovernment);
    txtGameInfo.setPosition(sf::Vector2f(uiPositionX + 500.f, 20.f));
    target.draw(txtGameInfo);
	txtAmusementTicket.setPosition(sf::Vector2f(uiPositionX + 500.f, 300.f));
    if (txtAmusementTicket.getString() != L"")
		target.draw(txtAmusementTicket);
}
void Renderer::drawButtons(sf::RenderTarget& target, ButtonManager& buttonManager) const
{
    const auto& buttonlist = buttonManager.getButtons();
	float buttonY = 300.f; // 初始Y位置
    for (const auto& [button, _] : buttonlist) {
		button->setPosition({ uiPositionX + 200.f, buttonY });
        buttonY += 60.f; // 每个按钮间隔60像素
	}
    buttonManager.setFont(font);
    buttonManager.draw(target);
}

sf::Vector2f Renderer::tileToPixel(int row, int col)
{
    return sf::Vector2f(col * tileSize, row * tileSize);
}
void Renderer::showDiceResult(int result)
{
    diceResult = result;
    diceClock.restart();
}
void Renderer::showProposal(const Proposal& proposal, Map& map)
{
	GameConfig& config = GameConfig::getInstance("config/game_config.json", "config/game_texts.json");
    if (proposal.type == ProposalType::EMPTY){
        txtProposal.setString(L"");
        map.resetAllTileState();
        return;
	}
	map.resetAllTileState(); // 清除之前的高亮
    std::wostringstream pss;
    pss << L"提案: " << config.proposalTypeToWstring(proposal.type) << L"\n";
    switch (proposal.type) {
        case ProposalType::BUILDING:
            pss << L"建筑类型: " << config.buildingTypeToWstring(proposal.buildingType) << L"\n";
		break;
        case ProposalType::TAX_RATE:
            pss << L"税率变化: " << proposal.taxRate * 100 << L"%\n";
            break;
        case ProposalType::ROAD:
        case ProposalType::RAILWAY:
            pss << L"地块数量: " << proposal.positions.size() << L"\n";
			break;
        default:
			break;
    }
    if (proposal.totalCost > 0)
    pss << L"预算：" << proposal.totalCost << L"\n";
    txtProposal.setString(pss.str());
    for (auto& position : proposal.positions)
    {
        map.getTile(position).setTileState(TileState::SELECTED);
    }
}
void Renderer::showBuildingsInfo(std::vector<BuildingType> buildingTypes)
{
    if (buildingTypes.empty()) {
        txtBuildings.setString(L"");
        return;
	}
    GameConfig& config = GameConfig::getInstance("config/game_config.json", "config/game_texts.json");
    std::wostringstream bss;
    bss << L"可建造建筑:\n";
    for (const auto& type : buildingTypes) {
        bss << config.buildingTypeToWstring(type) << L"\n";
		bss << L"  类型: " << config.buildingCategoryToWstring(config.buildingTypeToCategory(type)) << L"\n";
		bss << L"  建造成本: " << config.getBuildingConfig(type).defaultCost << L"\n";
		bss << L"  收入: " << config.getBuildingConfig(type).defaultIncome << L"\n";
        if (config.getBuildingConfig(type).defaultDuration > 0)
			bss << L"  游玩时间: " << config.getBuildingConfig(type).defaultDuration << L"回合\n";
    }
    txtBuildings.setString(bss.str());
}
void Renderer::showAmusementTicket(std::wstring ticketName, const AmusementTicket& ticket)
{
	GameConfig& config = GameConfig::getInstance("config/game_config.json", "config/game_texts.json");
    std::wostringstream tss;
    if (ticketName == L"")
    {
        txtAmusementTicket.setString(ticketName);
        return;
    }
    tss << ticketName << L"：\n";
    for (BuildingType type : { BuildingType::SKY_WHEEL, BuildingType::PIRATE_SHIP, BuildingType::SWING_RIDE, BuildingType::MERRY_GO_ROUND, BuildingType::DROP_TOWER, BuildingType::ROLLER_COASTER }) {
        std::wstring bname = config.buildingTypeToWstring(type);
        tss << bname << L"：" << (hasStamp(ticket, type) ? L"是" : L"否")<< L"\n";
	}
    txtAmusementTicket.setString(tss.str());
}