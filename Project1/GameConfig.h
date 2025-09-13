#pragma once
#include <string>
#include "GameTypes.h"
#include "json.hpp"
#include <unordered_map>
#include <utility>
class Building;
struct PairHash {
    std::size_t operator()(const std::pair<int, int>& p) const noexcept {
        // 把两个 32 位整数打包成一个 64 位整数，再哈希
        static_assert(sizeof(std::size_t) >= 8, "size_t must be at least 64-bit");
        std::size_t h1 = static_cast<std::size_t>(p.first);
        std::size_t h2 = static_cast<std::size_t>(p.second);
        return (h1 << 32) | h2;   // 简单融合，位运算即可
    }
};
using json = nlohmann::json;
struct BuildingConfig {
    std::string jsonPath;
    int defaultLevel = 1;
    int defaultCost = 1000;
    int defaultIncome = 200;
    int defaultDuration = 0;
};
struct RoadConfig {
    std::string jsonPath;
    int defaultCost = 100;
	int defaultIncome = 10;
};
struct RailwayConfig {
    std::string jsonPath;
    int defaultCost = 200;
    int defaultIncome = 20;
};
class GameConfig
{
private:
    json configData;
    json configTextData;
    bool loaded;
    std::string configPath;
    std::unordered_map<BuildingType, BuildingConfig> buildingConfigMap;
	std::unordered_multimap<std::pair<int, int>, BuildingType, PairHash> buildingTypeMap;
    std::unordered_map<RoadType, RoadConfig>roadConfigMap;
    std::unordered_map<RailwayType, RailwayConfig>railwayConfigMap;
	std::unordered_map<ItemType, int> itemPriceMap;
    std::unordered_map<std::string, std::wstring> displayTextMap; // 显示文本（宽字符串）
    std::unordered_map<std::string, std::string> logTextMap;      // 日志文本（窄字符串）

    void loadDisplayTexts();
    void loadLogTexts();
public:
    GameConfig(const std::string& configPath, const std::string& configTextPath);
	GameConfig(const GameConfig&) = delete; // 禁止拷贝构造
	GameConfig& operator=(const GameConfig&) = delete; // 禁止拷贝赋值
    static GameConfig& getInstance(const std::string& configPath = "config/game_config.json", const std::string & configTextPath = "config/game_texts.json") {
        static GameConfig instance(configPath, configTextPath);
        return instance;
	}
    static int getMapSize(int playerCount);
    std::wstring buildingTypeToWstring(BuildingType type) const;
    std::wstring buildingCategoryToWstring(BuildingCategory category) const;
    std::wstring roadTypeToWstring(RoadType type) const;
    std::wstring railwayTypeToWstring(RailwayType type) const;
    std::wstring itemTypeToWstring(ItemType type) const;
    std::wstring licenseTypeToWstring(LicenseType type) const;
    std::wstring playerStateToWstring(PlayerStateType state) const;
	std::wstring proposalTypeToWstring(ProposalType type) const;
    std::wstring playerStateToGuide(PlayerStateType state) const;
    static BuildingCategory buildingTypeToCategory(BuildingType type);
    static std::unique_ptr<Building> createBuilding(BuildingType type);
	void loadBuildingConfig();
	void loadBuildingTypeMap();
    void loadRoadConfig();
    void loadRailwayConfig();
	void loadItemPriceMap();
	BuildingType stringToBuildingType(const std::string& str) const;
    RoadType stringToRoadType(const std::string& str) const;
	RailwayType stringToRailwayType(const std::string& str) const;
	ItemType stringToItemType(const std::string& str) const;
    BuildingConfig getBuildingConfig(BuildingType type) const;
    std::vector<BuildingType> getBuildingTypesByCategoryAndLevel(BuildingCategory category, int level) const;
	int getRoadCost(RoadType type) const;
    int getRoadIncome(RoadType type) const;
    int getRailwayCost(RailwayType type) const;
	int getRailwayIncome(RailwayType type) const;
    int getItemPrice(ItemType type) const;
    bool isLoaded() const { return loaded; }
	const json& getConfigData() const { return configData; }
    std::wstring getDisplayText(const std::string& key) const;
    std::string getLogText(const std::string& key) const;
    std::wstring getFormattedDisplayText(const std::string& key, const std::unordered_map<std::wstring, std::wstring>& params) const;
	std::wstring getButtonText(const std::string& key) const;
};