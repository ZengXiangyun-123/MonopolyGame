#pragma once
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include "Map.h"
#include "Player.h"
#include "GameTypes.h"
#include "Item.h"
class Government;
class ButtonManager;
struct Proposal;
class Renderer {
public:
    explicit Renderer(const std::filesystem::path& fontPath, float size);

    // 每帧入口
    void render(sf::RenderWindow& window,
        Map& map,
        const std::vector<Player>& players,
        int currentPlayerIndex,
        const sf::Vector2i& mouseTile,
        PlayerStateType currentState,
        Government& government, ButtonManager& buttonManager);

    // 切换贴图
    void switchTileset(const std::string& tilesetName) {}

    // 开关各层
    void toggleMap() { showMapLayer = !showMapLayer; }
    void toggleRoad() { showRoadLayer = !showRoadLayer; }
    void toggleBuilding() { showBuildingLayer = !showBuildingLayer; }
    void toggleUI() { showUILayer = !showUILayer; }

    //把数据传过来的函数
    void showDiceResult(int result);
	void showProposal(const Proposal& proposal, Map& map);
	void showBuildingsInfo(std::vector<BuildingType> buildingTypes);
    void showAmusementTicket(std::wstring ticketName, const AmusementTicket& ticket);
	sf::Font& getFont() { return font; }
private:
    //地块大小
	float tileSize = 64;
    float uiPositionX = 0;
    // 字体
    sf::Font font;

    // 贴图
    std::unordered_map<std::string, sf::Texture> textures;
    std::string activeTileset;

    // 视图
    sf::View mapView;
    sf::View roadView;
    sf::View buildingView;
    sf::View uiView;

    // 可见性开关
    bool showMapLayer = true;
    bool showRoadLayer = true;
    bool showBuildingLayer = true;
    bool showUILayer = true;

    // 预置文本对象
    sf::Text txtTileInfo;
    sf::Text txtPlayerInfo;
    sf::Text txtControls;
    sf::Text txtBuildings;
    sf::Text txtDiceResult;
    sf::Text txtProposal;
    sf::Text txtGovernment;
    sf::Text txtGameInfo;
	sf::Text txtAmusementTicket;

    // 帮助函数
    void initViews(const sf::Vector2u& windowSize);
    void drawMap(sf::RenderTarget& target, Map& map);
    void drawRoads(sf::RenderTarget& target, const Map& map);
    void drawBuildings(sf::RenderTarget& target, const Map& map);
    void drawPlayers(sf::RenderTarget& target, const Map& map,
        const std::vector<Player>& players,
        int currentPlayerIndex);
    void drawUI(sf::RenderTarget& target,
        Map& map,
        const std::vector<Player>& players,
        int currentPlayerIndex,
        const sf::Vector2i& mouseTile,
        PlayerStateType currentState,
        const Government& government);
	void drawButtons(sf::RenderTarget& target, ButtonManager& buttonManager) const;

    // 行列 → 像素
    sf::Vector2f tileToPixel(int row, int col);

	//骰子结果文本
	int diceResult = 0;
	sf::Clock diceClock; // 用于控制骰子结果显示时间
};