#pragma once
#include <iostream>
#include "GameTypes.h"
#include "Government.h"
class Player; // 前向声明，避免循环依赖
class Game; // 前向声明，避免循环依赖
class Building
{
private:
	std::wstring name;          // 建筑名称
	BuildingType type;    // 建筑类型
	int level = 1;         // 建筑等级
	int cost = 0;              // 建筑成本
	int income = 0;            // 建筑收入
public:
	Building(BuildingType type);
	virtual ~Building() = default;
	virtual void addEntranceButton(Game& game) {
		std::cout << "与建筑 " << static_cast<int>(type) << " 互动\n";
	}
	virtual void exit(Game& game) {
		std::cout << "退出与建筑 " << static_cast<int>(type) << " 互动\n";
	}
	std::wstring getName() const { return name; }
	BuildingType getType() const { return type; }
	int getLevel() const { return level; }
	int getCost() const { return cost; }
	int getIncome() const { return income; }
	void setName(const std::wstring& newName) { name = newName; }
	void setType(BuildingType newType) { type = newType; }
	void setLevel(int newLevel) { level = newLevel; }
	void setCost(int newCost) { cost = newCost; }
};
class EmptyBuilding : public Building
{
	public:
	EmptyBuilding(BuildingType type) : Building(type) {}
};
class StartBuilding : public Building
{
public:
	StartBuilding(BuildingType type) : Building(type) {}
	void addEntranceButton(Game& game) override;
};
class GovernmentBuilding : public Building
{
public:
	GovernmentBuilding(BuildingType type) : Building(type) {}
	Proposal& getCurrentProposal() { return currentProposal; }
	void addEntranceButton(Game& game) override;
	void exit(Game& game) override;
private:
	Proposal currentProposal; // 当前提案
	BuildingCategory selectedBuildingCategory = BuildingCategory::EMPTY; // 选中的建筑类别
	std::vector<BuildingType> selectedBuildingTypes; // 选中的建筑类型
	void addSubmittingProposalButton(Game& game);
	void startBuildingProposal(Game& game);
	void startRoadProposal(Game& game);
	void startRailwayProposal(Game& game);
	void startTaxRateProposal(Game& game);
	void addBuildingButtons(Game& game);
	void setTileBlocked(Game& game) const;
};
class AmusementBuilding : public Building
{
private:
	int duration;
public:
	AmusementBuilding(BuildingType type);
	int getDuration() const { return duration; }
	void setDuration(int newDuration) { duration = newDuration; }
	void addEntranceButton(Game& game) override;
};