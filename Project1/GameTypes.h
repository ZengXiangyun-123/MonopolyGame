#pragma once
// 建筑类型枚举
enum class BuildingCategory
{
    EMPTY = 0,
    START = 1,
    GOVERNMENT = 2,
    AMUSEMENT = 3, // 游乐设施
	COUNT // 用于统计建筑类别数量
};
enum class BuildingType
{
    EMPTY = 0,
    START = 1,
	SECOND_START = 2, // 第二起点
	THIRD_START = 3, // 第三起点
    GOVERNMENT = 4,
	SECOND_GOVERNMENT = 5, // 第二市政府
	THIRD_GOVERNMENT = 6, // 第三市政府
    SKY_WHEEL = 7,
	ROLLER_COASTER = 8,
	PIRATE_SHIP = 9,
	DROP_TOWER = 10,
	MERRY_GO_ROUND = 11,
	SWING_RIDE = 12,
};

// 公路类型枚举
enum class RoadType
{
    EMPTY = 0,
    HIGHWAY = 1,
    MOTORWAY = 2,
};

// 铁路类型枚举
enum class RailwayType
{
    EMPTY = 0,
    RAILWAY = 1,
    HIGH_SPEED_RAILWAY = 2,
};

// 道具类型枚举
enum class ItemType
{
    EMPTY = 0,
	AMUSEMENT_TICKET = 1,
    MAGICAL_DICE = 2,
    MARAUDERS_MAP = 3,
};

// 许可证类型枚举
enum class LicenseType
{
    EMPTY = 0,
    SECOND_BUILDING_LICENSE = 1,
    THIRD_BUILDING_LICENSE = 2,
};
enum class PlayerStateType
{
    IDLE = 0,
    PLANNING_ROUTE = 1,
    MOVING = 2,
	INTERACTING_WITH_TILE = 3,
	INTERACTING_WITH_BUILDING = 4,
	CONSTRUCTING_BUILDING = 5,
	STAYING = 6, // 停留状态
	BANKRUPT = 7, // 破产状态
	VOTING = 8, // 投票状态
};
enum class ProposalType
{
    EMPTY = 0,
    BUILDING = 1, // 建筑提案
    ROAD = 2,     // 道路提案
    RAILWAY = 3,  // 铁路提案
	TAX_RATE = 4, // 税率提案
	COUNT // 用于统计提案类型数量
};
enum class TileState
{
    NORMAL = 0,
    SELECTED = 1, // 选中状态（用于显示路线等）
	BLOCKED = 2,  // 阻塞状态（未来可能用于某些事件）
};