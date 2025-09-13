#pragma once
#include "GameTypes.h"
struct AmusementTicket
{
	bool skyWheelStamp = false;
	bool pirateShipStamp = false;
	bool swingRideStamp = false;
	bool merryGoRoundStamp = false;
	bool dropTowerStamp = false;
	bool rollerCoasterStamp = false;
};
inline void stampAmusementTicket(AmusementTicket& ticket, BuildingType type) {
    switch (type) {
    case BuildingType::SKY_WHEEL:        ticket.skyWheelStamp = true; break;
    case BuildingType::ROLLER_COASTER:   ticket.rollerCoasterStamp = true; break;
    case BuildingType::PIRATE_SHIP:      ticket.pirateShipStamp = true; break;
    case BuildingType::DROP_TOWER:       ticket.dropTowerStamp = true; break;
    case BuildingType::MERRY_GO_ROUND:   ticket.merryGoRoundStamp = true; break;
    case BuildingType::SWING_RIDE:       ticket.swingRideStamp = true; break;
    default: break; // 非游乐设施类型，忽略
    }
}
inline bool hasStamp(const AmusementTicket& ticket, BuildingType type) {
    switch (type) {
    case BuildingType::SKY_WHEEL:        return ticket.skyWheelStamp;
    case BuildingType::ROLLER_COASTER:   return ticket.rollerCoasterStamp;
    case BuildingType::PIRATE_SHIP:      return ticket.pirateShipStamp;
    case BuildingType::DROP_TOWER:       return ticket.dropTowerStamp;
    case BuildingType::MERRY_GO_ROUND:   return ticket.merryGoRoundStamp;
    case BuildingType::SWING_RIDE:       return ticket.swingRideStamp;
    default: return false;
    }
}