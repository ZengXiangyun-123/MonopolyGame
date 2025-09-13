#pragma once
#include <vector>
#include <string>
#include <SFML/System/Vector2.hpp>
#include "GameTypes.h"
class Map; // 前向声明，避免循环依赖
class Game;
struct AmusementTicket; // 前向声明，避免循环依赖
struct Proposal
{
	std::vector<sf::Vector2i> positions; // 提案位置（地块坐标）
	ProposalType type = ProposalType::EMPTY; // 提案类型
	BuildingType buildingType = BuildingType::EMPTY; // 建筑类型（如果是建筑提案）
	int level = 0; // 建筑等级（如果是建筑提案）
	double taxRate = 0;
	int totalCost = 0; // 金额
	bool accepted = false; // 是否被接受
	int voteYes = 0; // 支持票数
	int voteNo = 0; // 反对票数
};
class Government
{
private:
	int money; // 政府资金
	double taxRate;
	std::vector<Proposal> proposals; // 提案列表
public:
	Government(int initialMoney, double initialRate) : money(initialMoney), taxRate(initialRate)
	{}
	void addProposal(const Proposal& proposal);
	std::vector<Proposal>& getProposals() {
		return proposals;
	}
	int getMoney() const {
		return money;
	}
	double getTaxRate() const {
		return taxRate;
	}
	void setMoney(int newMoney) {
		money = newMoney;
	}
	void collectTax(int& income);
	Proposal createProposal(ProposalType type, sf::Vector2i position,
		BuildingType buildingType, int level, int totalCost = 0);
	Proposal createProposal(ProposalType type, double newTaxRate);
	Proposal createProposal(ProposalType type);
	Proposal createProposal(ProposalType type, const std::vector<sf::Vector2i>& positions, int totalCost = 0);
	void executeProposals(Game& game);
	void setProposalAccepted(Game& game);
};

