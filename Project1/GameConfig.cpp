#include "GameConfig.h"
#include <stdexcept>
#include <iostream>
#include "GameTypes.h"
#include "Building.h"
#include <fstream>
#include "SFML/Graphics.hpp"
#include <locale>
#include <codecvt>
using std::ifstream;
using std::cerr;
using std::cout;
using std::endl;
using std::string;
using std::wstring;
using std::unique_ptr;
using std::make_unique;
using std::unordered_map;
using json = nlohmann::json;
GameConfig::GameConfig(const std::string& path = "config/game_config.json", const std::string& configTextPath = "config/game_texts.json") :configPath(path), loaded(false)
{
    try {
        ifstream file(configPath);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open config file: " + configPath);
        }
        file >> configData;
        file.close();
        loaded = true;
    }
    catch (const std::exception& e) {
        cerr << "Error loading game configuration: " << e.what() << endl;
    }
    try {
        ifstream textFile(configTextPath);
        if (!textFile.is_open()) {
            throw std::runtime_error("Failed to open config text file: " + configTextPath);
        }
        textFile >> configTextData;
        textFile.close();
    }
    catch (const std::exception& e) {
        cerr << "Error loading game text configuration: " << e.what() << endl;
	}
	loadBuildingConfig(); // 加载建筑配置
	loadBuildingTypeMap(); // 加载建筑类型映射
	loadRoadConfig(); // 加载道路配置
	loadRailwayConfig(); // 加载铁路配置
	loadDisplayTexts(); // 加载显示文本
	loadLogTexts(); // 加载日志文本
}
int GameConfig::getMapSize(int playerCount)
{
    switch (playerCount)
    {
    case 2: return 11;
    case 4: return 15;
    default: throw std::invalid_argument("invalid player count");
    }
}
wstring GameConfig::buildingTypeToWstring(BuildingType type) const {
    static const unordered_map<BuildingType, string> typeMap = {
        {BuildingType::EMPTY, "EMPTY"},
        {BuildingType::START, "START"},
        {BuildingType::SECOND_START, "SECOND_START"},
        {BuildingType::THIRD_START, "THIRD_START"},
        {BuildingType::GOVERNMENT, "GOVERNMENT"},
        {BuildingType::SECOND_GOVERNMENT, "SECOND_GOVERNMENT"},
        {BuildingType::THIRD_GOVERNMENT, "THIRD_GOVERNMENT"},
        {BuildingType::SKY_WHEEL, "SKY_WHEEL"},
        {BuildingType::ROLLER_COASTER, "ROLLER_COASTER"},
        {BuildingType::PIRATE_SHIP, "PIRATE_SHIP"},
        {BuildingType::DROP_TOWER, "DROP_TOWER"},
        {BuildingType::MERRY_GO_ROUND, "MERRY_GO_ROUND"},
        {BuildingType::SWING_RIDE, "SWING_RIDE"}
    };

    auto it = typeMap.find(type);
    if (it != typeMap.end()) {
        return getDisplayText("building_type_" + it->second);
    }
    return getDisplayText("building_type_EMPTY");
}

wstring GameConfig::buildingCategoryToWstring(BuildingCategory category) const
{
    static const unordered_map<BuildingCategory, string> typeMap = {
        {BuildingCategory::EMPTY, "EMPTY"},
        {BuildingCategory::START, "START"},
        {BuildingCategory::GOVERNMENT, "GOVERNMENT"},
        {BuildingCategory::AMUSEMENT, "AMUSEMENT"}
    };

    auto it = typeMap.find(category);
    if (it != typeMap.end()) {
        return getDisplayText("building_category_" + it->second);
    }
    return getDisplayText("building_category_EMPTY");
}
wstring GameConfig::roadTypeToWstring(RoadType type) const {
    static const unordered_map<RoadType, string> typeMap = {
        {RoadType::EMPTY, "EMPTY"},
        {RoadType::HIGHWAY, "HIGHWAY"},
        {RoadType::MOTORWAY, "MOTORWAY"}
	};
    auto it = typeMap.find(type);
    if (it != typeMap.end()) {
        return getDisplayText("road_type_" + it->second);
    }
	return getDisplayText("road_type_EMPTY");
}
wstring GameConfig::railwayTypeToWstring(RailwayType type) const {
    static const unordered_map<RailwayType, string> typeMap = {
        {RailwayType::EMPTY, "EMPTY"},
        {RailwayType::RAILWAY, "RAILWAY"},
        {RailwayType::HIGH_SPEED_RAILWAY, "HIGH_SPEED_RAILWAY"}
    };
    auto it = typeMap.find(type);
    if (it != typeMap.end()) {
        return getDisplayText("railway_type_" + it->second);
    }
	return getDisplayText("railway_type_EMPTY");
}
wstring GameConfig::itemTypeToWstring(ItemType type) const {
    static const unordered_map<ItemType, string> typeMap = {
        {ItemType::EMPTY, "EMPTY"},
        {ItemType::AMUSEMENT_TICKET, "AMUSEMENT_TICKET"},
        {ItemType::MAGICAL_DICE, "MAGICAL_DICE"},
        {ItemType::MARAUDERS_MAP, "MARAUDERS_MAP"}
    };
    auto it = typeMap.find(type);
    if (it != typeMap.end()) {
        return getDisplayText("item_type_" + it->second);
    }
	return getDisplayText("item_type_EMPTY");
}
wstring GameConfig::licenseTypeToWstring(LicenseType type) const {
    static const unordered_map<LicenseType, string> typeMap = {
        {LicenseType::EMPTY, "EMPTY"},
        {LicenseType::SECOND_BUILDING_LICENSE, "SECOND_BUILDING_LICENSE"},
        {LicenseType::THIRD_BUILDING_LICENSE, "THIRD_BUILDING_LICENSE"}
    };
    auto it = typeMap.find(type);
    if (it != typeMap.end()) {
        return getDisplayText("license_type_" + it->second);
    }
	return getDisplayText("license_type_EMPTY");
}
wstring GameConfig::playerStateToWstring(PlayerStateType state) const {
    static const unordered_map<PlayerStateType, string> typeMap = {
        {PlayerStateType::IDLE, "IDLE"},
        {PlayerStateType::PLANNING_ROUTE, "PLANNING_ROUTE"},
        {PlayerStateType::MOVING, "MOVING"},
        {PlayerStateType::INTERACTING_WITH_TILE, "INTERACTING_WITH_TILE"},
        {PlayerStateType::INTERACTING_WITH_BUILDING, "INTERACTING_WITH_BUILDING"},
        {PlayerStateType::CONSTRUCTING_BUILDING, "CONSTRUCTING_BUILDING"},
        {PlayerStateType::STAYING, "STAYING"},
        {PlayerStateType::BANKRUPT, "BANKRUPT"},
        {PlayerStateType::VOTING, "VOTING"}
    };
    auto it = typeMap.find(state);
    if (it != typeMap.end()) {
        return getDisplayText("player_state_" + it->second);
    }
	return getDisplayText("player_state_IDLE");
}
wstring GameConfig::proposalTypeToWstring(ProposalType type) const {
    static const unordered_map<ProposalType, string> typeMap = {
        {ProposalType::EMPTY, "EMPTY"},
        {ProposalType::BUILDING, "BUILDING"},
        {ProposalType::ROAD, "ROAD"},
        {ProposalType::RAILWAY, "RAILWAY"},
        {ProposalType::TAX_RATE, "TAX_RATE"}
    };
    auto it = typeMap.find(type);
    if (it != typeMap.end()) {
        return getDisplayText("proposal_type_" + it->second);
    }
	return getDisplayText("proposal_type_EMPTY");
}
wstring GameConfig::playerStateToGuide(PlayerStateType state) const
{
    static const unordered_map<PlayerStateType, string> typeMap = {
        {PlayerStateType::IDLE, "IDLE"},
        {PlayerStateType::PLANNING_ROUTE, "PLANNING_ROUTE"},
        {PlayerStateType::MOVING, "MOVING"},
        {PlayerStateType::INTERACTING_WITH_TILE, "INTERACTING_WITH_TILE"},
        {PlayerStateType::INTERACTING_WITH_BUILDING, "INTERACTING_WITH_BUILDING"},
        {PlayerStateType::CONSTRUCTING_BUILDING, "CONSTRUCTING_BUILDING"},
        {PlayerStateType::STAYING, "STAYING"},
        {PlayerStateType::BANKRUPT, "BANKRUPT"},
        {PlayerStateType::VOTING, "VOTING"}
	};
    auto it = typeMap.find(state);
    if (it != typeMap.end()) {
        return getDisplayText("state_guide_" + it->second);
	}
}
void GameConfig::loadBuildingConfig() {
    if (!loaded) return;
    try {
        for (const auto& item : configData["building_types"].items()) 
        {
            for (const auto& subItem : item.value().items()) 
            {
				BuildingType type = stringToBuildingType(subItem.key());
                BuildingConfig config;
                config.jsonPath = subItem.key();
                config.defaultLevel = subItem.value().value("level", 0);
                config.defaultCost = subItem.value().value("cost", 0);
                config.defaultIncome = subItem.value().value("income", 0);
                config.defaultDuration = subItem.value().value("duration", 0);
				buildingConfigMap[type] = config;
			}
        }
    }
    catch (const std::exception& e) {
        cerr << "Error loading building configuration: " << e.what() << endl;
    }
}
void GameConfig::loadBuildingTypeMap() {
    if (!loaded) return;
    try {
        for (const auto& item : configData["building_types"].items()) {
            for (const auto& subItem : item.value().items()) {
				BuildingCategory category = buildingTypeToCategory(stringToBuildingType(subItem.key()));
                BuildingType type = stringToBuildingType(subItem.key());
				int level = subItem.value().value("level", 0);
                buildingTypeMap.emplace(std::make_pair(level, static_cast<int>(category)), type);
            }
        }
    }
    catch (const std::exception& e) {
        cerr << "Error loading building type map: " << e.what() << endl;
    }
}
void GameConfig::loadRoadConfig() {
    if (!loaded) return;
    try {
        for (const auto& item : configData["road_types"].items())
        {
			RoadType type = stringToRoadType(item.key());
            RoadConfig config;
            config.jsonPath = item.value().value("json_path", "");
            config.defaultCost = item.value().value("cost", 0);
            config.defaultIncome = item.value().value("income", 0);
            // 这里可以将config存储到一个map中
            roadConfigMap[type] = config; // 假设有一个roadConfigMap
        }
    }
    catch (const std::exception& e) {
        cerr << "Error loading road configuration: " << e.what() << endl;
    }
}
void GameConfig::loadRailwayConfig() {
    if (!loaded) return;
    try {
        for (const auto& item : configData["railway_types"].items())
        {
			RailwayType type = stringToRailwayType(item.key());
            RailwayConfig config;
            config.jsonPath = item.value().value("json_path", "");
            config.defaultCost = item.value().value("cost", 0);
            config.defaultIncome = item.value().value("income", 0);
            // 这里可以将config存储到一个map中
            railwayConfigMap[type] = config; // 假设有一个railwayConfigMap
        }
    }
    catch (const std::exception& e) {
        cerr << "Error loading railway configuration: " << e.what() << endl;
    }
}
void GameConfig::loadItemPriceMap() {
    if (!loaded) return;
    try {
        for (const auto& item : configData["item_types"].items()) {
			ItemType type = stringToItemType(item.key());
            int price = item.value().get<int>();
            itemPriceMap[type] = price;
        }
    }
    catch (const std::exception& e) {
        cerr << "Error loading item price map: " << e.what() << endl;
    }
}
BuildingType GameConfig::stringToBuildingType(const string& str) const {
    static const unordered_map<string, BuildingType> typeMap = {
        {"empty_building", BuildingType::EMPTY},
        {"start", BuildingType::START},
        {"second_start", BuildingType::SECOND_START},
        {"third_start", BuildingType::THIRD_START},
        {"government", BuildingType::GOVERNMENT},
        {"second_government", BuildingType::SECOND_GOVERNMENT},
		{"third_government", BuildingType::THIRD_GOVERNMENT},
        {"sky_wheel", BuildingType::SKY_WHEEL},
        {"roller_coaster", BuildingType::ROLLER_COASTER},
        {"pirate_ship", BuildingType::PIRATE_SHIP},
        {"drop_tower", BuildingType::DROP_TOWER},
        {"merry_go_round", BuildingType::MERRY_GO_ROUND},
        {"swing_ride", BuildingType::SWING_RIDE}
	};
    auto it = typeMap.find(str);
    if (it != typeMap.end()) {
        return it->second;
    }
    else {
        throw std::invalid_argument("Invalid building type string: " + str);
	}
}
RoadType GameConfig::stringToRoadType(const string& str) const {
    static const unordered_map<string, RoadType> typeMap = {
        {"highway", RoadType::HIGHWAY},
        {"motorway", RoadType::MOTORWAY}
    };
    auto it = typeMap.find(str);
    if (it != typeMap.end()) {
        return it->second;
    }
    else {
        throw std::invalid_argument("Invalid road type string: " + str);
    }
}
RailwayType GameConfig::stringToRailwayType(const string& str) const {
    static const unordered_map<string, RailwayType> typeMap = {
        {"railway", RailwayType::RAILWAY},
        {"high_speed_railway", RailwayType::HIGH_SPEED_RAILWAY}
    };
    auto it = typeMap.find(str);
    if (it != typeMap.end()) {
        return it->second;
    }
    else {
        throw std::invalid_argument("Invalid railway type string: " + str);
    }
}
ItemType GameConfig::stringToItemType(const string& str) const {
    static const unordered_map<string, ItemType> typeMap = {
        {"magical_dice", ItemType::MAGICAL_DICE},
        {"marauders_map", ItemType::MARAUDERS_MAP}
    };
    auto it = typeMap.find(str);
    if (it != typeMap.end()) {
        return it->second;
    }
    else {
        throw std::invalid_argument("Invalid item type string: " + str);
    }
}
BuildingConfig GameConfig::getBuildingConfig(BuildingType type) const {
    auto it = buildingConfigMap.find(type);
    if (it != buildingConfigMap.end()) {
        return it->second;
    }
    else {
        throw std::invalid_argument("Building type not found in configuration");
    }
}
std::vector<BuildingType> GameConfig::getBuildingTypesByCategoryAndLevel(BuildingCategory category, int level) const{
    std::vector<BuildingType> types;
    auto range = buildingTypeMap.equal_range(std::make_pair(level, static_cast<int>(category)));
    for (auto it = range.first; it != range.second; ++it) {
        types.push_back(it->second);
    }
    return types;
}
BuildingCategory GameConfig::buildingTypeToCategory(BuildingType type) {
    switch (type)
    {
	case BuildingType::EMPTY: return BuildingCategory::EMPTY;
	case BuildingType::START: 
	case BuildingType::SECOND_START:
	case BuildingType::THIRD_START:
        return BuildingCategory::START;
	case BuildingType::GOVERNMENT: 
	case BuildingType::SECOND_GOVERNMENT:
	case BuildingType::THIRD_GOVERNMENT:
        return BuildingCategory::GOVERNMENT;
	case BuildingType::SKY_WHEEL:
	case BuildingType::ROLLER_COASTER:
	case BuildingType::PIRATE_SHIP:
	case BuildingType::DROP_TOWER:
	case BuildingType::MERRY_GO_ROUND:
	case BuildingType::SWING_RIDE:
        return BuildingCategory::AMUSEMENT; // 游乐设施
    default:return BuildingCategory::EMPTY;
    }
}
unique_ptr<Building> GameConfig::createBuilding(BuildingType type) {
    switch (buildingTypeToCategory(type)) {
    case BuildingCategory::AMUSEMENT: return make_unique<AmusementBuilding>(type);
    case BuildingCategory::GOVERNMENT: return make_unique<GovernmentBuilding>(type);
    case BuildingCategory::START: return make_unique<StartBuilding>(type);
    default: return make_unique<EmptyBuilding>(type);
    }
}
int GameConfig::getRoadCost(RoadType type) const {
    auto it = roadConfigMap.find(type);
    if (it != roadConfigMap.end()) {
        return it->second.defaultCost;
    }
    else {
        throw std::invalid_argument("Road type not found in configuration");
    }
}
int GameConfig::getRoadIncome(RoadType type) const {
    auto it = roadConfigMap.find(type);
    if (it != roadConfigMap.end()) {
        return it->second.defaultIncome;
    }
    else {
        throw std::invalid_argument("Road type not found in configuration");
    }
}
int GameConfig::getRailwayCost(RailwayType type) const {
    auto it = railwayConfigMap.find(type);
    if (it != railwayConfigMap.end()) {
        return it->second.defaultCost;
    }
    else {
        throw std::invalid_argument("Railway type not found in configuration");
    }
}
int GameConfig::getRailwayIncome(RailwayType type) const {
    auto it = railwayConfigMap.find(type);
    if (it != railwayConfigMap.end()) {
        return it->second.defaultIncome;
    }
    else {
        throw std::invalid_argument("Railway type not found in configuration");
    }
}
int GameConfig::getItemPrice(ItemType type) const {
    auto it = itemPriceMap.find(type);
    if (it != itemPriceMap.end()) {
        return it->second;
    }
    else {
        throw std::invalid_argument("Item type not found in configuration");
    }
}
void GameConfig::loadDisplayTexts() {
    if (!loaded) return;
    static const std::vector<std::string> textCategories = {
        "building_type",
        "building_category",
        "road_type",
        "railway_type",
        "item_type",
        "license_type",
        "player_state",
        "proposal_type",
        "state_guide",
        "ui_text",
        "button"
	};
    try {
        for (const auto& category : textCategories) {
            if (configTextData.contains(category)) {
                for (const auto& item : configTextData[category].items()) {
					std::string key = category + "_" + item.key();
                    std::string utf8Str = item.value().get<std::string>();
                    displayTextMap[key] = sf::String::fromUtf8(utf8Str.begin(), utf8Str.end()).toWideString();
                }
            }
		}
    }
    catch (const std::exception& e) {
        cerr << "Error loading display texts: " << e.what() << endl;
    }
}

void GameConfig::loadLogTexts() {
    if (!loaded) return;

    try {
        if (configTextData.contains("log_message")) {
            for (const auto& item : configData["log_message"].items()) {
                logTextMap[item.key()] = item.value().get<std::string>();
            }
        }
    }
    catch (const std::exception& e) {
        cerr << "Error loading log texts: " << e.what() << endl;
    }
}
std::wstring GameConfig::getDisplayText(const std::string& key) const {
    auto it = displayTextMap.find(key);
    if (it != displayTextMap.end()) {
        return it->second;
    }
    return L"[" + sf::String(key).toWideString() + L"]"; // 返回键名作为占位符
}

std::string GameConfig::getLogText(const std::string& key) const {
    auto it = logTextMap.find(key);
    if (it != logTextMap.end()) {
        return it->second;
    }
    return "[" + key + "]"; // 返回键名作为占位符
}

std::wstring GameConfig::getFormattedDisplayText(const std::string& key, const std::unordered_map<std::wstring, std::wstring>& params) const {
    std::wstring text = getDisplayText(key);
    for (auto& param : params)
    {
        std::wstring placeholder = L"{" + param.first + L"}";
        size_t pos = text.find(placeholder);
        while (pos != std::wstring::npos) {
            text.replace(pos, placeholder.length(), param.second);
            pos = text.find(placeholder, pos + param.second.length());
    }
    return text;
}
std::wstring GameConfig::getButtonText(const std::string & key) const {
    return getDisplayText("button_" + key);
}