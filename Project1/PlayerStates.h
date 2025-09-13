#pragma once
#include "GameTypes.h"
#include <vector>
#include <SFML/Graphics.hpp>
class Game;
class PlayerState
{
public:
	virtual void enter(Game& game) = 0;
	virtual void handleInput(Game& game, std::optional<sf::Event> event) = 0;
	virtual void update(Game& game) = 0;
	virtual void exit(Game& game) = 0;
};
class IdleState : public PlayerState
{
	void enter(Game& game) override;
	void handleInput(Game& game, std::optional<sf::Event> event) override;
	void update(Game& game) override;
	void exit(Game& game) override;
};
class MovingState : public PlayerState
{
	void enter(Game& game) override;
	void handleInput(Game& game, std::optional<sf::Event> event) override;
	void update(Game& game) override;
	void exit(Game& game) override;
};
class PlanningRouteState : public PlayerState
{
	void enter(Game& game) override;
	void handleInput(Game& game, std::optional<sf::Event> event) override;
	void update(Game& game) override;
	void exit(Game& game) override;
};
class InteractingWithTileState : public PlayerState
{
	void enter(Game& game) override;
	void handleInput(Game& game, std::optional<sf::Event> event) override;
	void update(Game& game) override;
	void exit(Game& game) override;
};
class ConstructingBuildingState : public PlayerState
{
public:
	void enter(Game& game) override;
	void handleInput(Game& game, std::optional<sf::Event> event) override;
	void update(Game& game) override;
	void exit(Game& game) override;
private:
	int selectedBuildingLevel = 0; // 选中的建筑等级
	BuildingCategory selectedBuildingCategory = BuildingCategory::EMPTY; // 选中的建筑类别
	std::vector<BuildingType> selectedBuildingTypes; // 选中的建筑类型
	void addBuildingButtons(Game& game);
};
class InteractingWithBuildingState : public PlayerState
{
public:
	void enter(Game& game) override;
	void handleInput(Game& game, std::optional<sf::Event> event) override;
	void update(Game& game) override;
	void exit(Game& game) override;
};
class StayingState : public PlayerState
{
public:
	void enter(Game& game) override;
	void handleInput(Game& game, std::optional<sf::Event> event) override;
	void update(Game& game) override;
	void exit(Game& game) override;
};
class BankruptState : public PlayerState
{
public:
	void enter(Game& game) override;
	void handleInput(Game& game, std::optional<sf::Event> event) override;
	void update(Game& game) override;
	void exit(Game& game) override;
};
class VotingState : public PlayerState
{
public:
	void enter(Game& game) override;
	void handleInput(Game& game, std::optional<sf::Event> event) override;
	void update(Game& game) override;
	void exit(Game& game) override;
private:
	int selectedProposalIndex = 0; // 选中的提案索引
	void handleNextProposal(Game& game);
};