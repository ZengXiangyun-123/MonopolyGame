#include "Government.h"
#include <iostream>
#include "Map.h"
#include "Item.h"
#include "Game.h"
using std::cout;
using std::endl;
using std::vector;
using std::string;
void Government::addProposal(const Proposal& proposal) {
	if (proposal.totalCost > money) {
		std::cout << "提案总成本超过政府资金，无法添加提案。" << std::endl;
		return; // 如果提案总成本超过政府资金，则不添加
	}
	proposals.push_back(proposal);
}
void Government::collectTax(int& income) {
	int tax = static_cast<int>(income * taxRate);
	money += tax;
	income -= tax; // 从收入中扣除税收
}
Proposal Government::createProposal(ProposalType type, sf::Vector2i position, BuildingType buildingType, int level, int totalCost) {
	if (type == ProposalType::BUILDING) {
		std::vector<sf::Vector2i> positions;
		positions.push_back(position);
		return { positions, type, buildingType, level, taxRate, totalCost, false, 0, 0 };
	}
	return { {}, ProposalType::EMPTY, BuildingType::EMPTY, 0, taxRate, 0, false, 0, 0 };
}
Proposal Government::createProposal(ProposalType type, double newTaxRate) {
	if (type == ProposalType::TAX_RATE) {
		return { {}, type, BuildingType::EMPTY, 0, newTaxRate, 0, false, 0, 0 };
	}
	return { {}, ProposalType::EMPTY, BuildingType::EMPTY, 0, taxRate, 0, false, 0, 0 };
}
Proposal Government::createProposal(ProposalType type) {
	return { {}, ProposalType::EMPTY, BuildingType::EMPTY, 0, taxRate, 0, false, 0, 0 };
}
Proposal Government::createProposal(ProposalType type, const std::vector<sf::Vector2i>& positions, int totalCost) {
	if (type == ProposalType::ROAD || type == ProposalType::RAILWAY) {
		return { positions, type, BuildingType::EMPTY, 0, taxRate, totalCost, false, 0, 0 };
	}
	return { {}, ProposalType::EMPTY, BuildingType::EMPTY, 0, taxRate, 0, false, 0, 0 };
}
void Government::executeProposals(Game& game){
	Map& map = game.getMap();
	auto& builtAmusementBuilding = game.getBuiltAmusementBuildings();
	for (auto& proposal : proposals) {
		if (proposal.accepted && proposal.totalCost <= money) {
			switch (proposal.type) {
			case ProposalType::BUILDING:
				// 执行建筑提案逻辑
				for (const auto& pos : proposal.positions) {
					Tile& tile = map.getTile(pos);
					if (tile.getOwner() == -1) { // 确保地块未被占用
						tile.setBuildingType(proposal.level, proposal.buildingType); // 设置建筑类型和等级
						stampAmusementTicket(builtAmusementBuilding, proposal.buildingType); // 标记已建造的游乐设施
					}
				}
				money -= proposal.totalCost; // 扣除资金					
				break;
			case ProposalType::ROAD:
				// 执行道路提案逻辑
				for (const auto& pos : proposal.positions) {
					Tile& tile = map.getTile(pos);
					switch (tile.getRoadType())
					{
					case RoadType::EMPTY:
						tile.setRoadType(RoadType::HIGHWAY); // 假设添加的是高速公路
						cout << "已成功添加公路到地块: (" << tile.getPosition().x << "," << tile.getPosition().y << ")" << endl;
						break;
					case RoadType::HIGHWAY:
						tile.setRoadType(RoadType::MOTORWAY); // 假设添加的是高速公路
						cout << "已成功升级为高速公路到地块: (" << tile.getPosition().x << "," << tile.getPosition().y << ")" << endl;
						break;
					case RoadType::MOTORWAY:
						cout << "该地块已有高速公路，无法添加" << endl;
						break;
					default:
						cout << "未知的公路类型，无法添加" << endl;
						return;
					}
				}
				money -= proposal.totalCost; // 扣除资金
				break;
			case ProposalType::RAILWAY:
				// 执行铁路提案逻辑
				for (const auto& pos : proposal.positions) {
					Tile& tile = map.getTile(pos);
					switch (tile.getRailwayType())
					{
					case RailwayType::EMPTY:
						tile.setRailwayType(RailwayType::RAILWAY); // 假设添加的是铁路
						cout << "已成功添加铁路到地块: (" << tile.getPosition().x << "," << tile.getPosition().y << ")" << endl;
						break;
					case RailwayType::RAILWAY:
						tile.setRailwayType(RailwayType::HIGH_SPEED_RAILWAY); // 升级为高速铁路
						cout << "已成功升级为高速铁路到地块: (" << tile.getPosition().x << "," << tile.getPosition().y << ")" << endl;
						break;
					case RailwayType::HIGH_SPEED_RAILWAY:
						cout << "该地块已有高速铁路，无法添加" << endl;
						break;
					default:
						cout << "未知的铁路类型，无法添加" << endl;
						return;
					}
				}
				money -= proposal.totalCost; // 扣除资金
				break;
			case ProposalType::TAX_RATE:
				taxRate += proposal.taxRate; // 更新税率
				break;
			default:
				break;
				}
			}
	}
	proposals.clear(); // 清空已执行的提案
}
void Government::setProposalAccepted(Game& game)
{
	Dice& dice = game.getDice(1);
	Renderer& renderer = game.getRenderer();
	for (auto& proposal : proposals)
	{
		if (proposal.voteYes > proposal.voteNo)proposal.accepted = true;
		if (proposal.voteYes == proposal.voteNo)
		{
			int number = dice.roll(); // 平局时重新掷骰子
			renderer.showDiceResult(number);
			if (number % 2 == 0)
			{
				proposal.accepted = true; // 偶数时接受提案
			}
			else
			{
				proposal.accepted = false; // 奇数时拒绝提案
			}
		}
	}
}