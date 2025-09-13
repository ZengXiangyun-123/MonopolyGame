#include "PlayerStates.h"
#include "Game.h"
#include <SFML/System.hpp>
#include "GameConfig.h"
void IdleState::enter(Game& game)
{
	ButtonManager& buttonManager = game.getButtonManager();
	GameConfig& config = GameConfig::getInstance();
	ButtonFactory& buttonFactory = game.getButtonFactory();
	Map& map = game.getMap();
	Player& player = game.getCurrentPlayer();
	Government& government = game.getGovernment();
	sf::Font& font = game.getRenderer().getFont();
	int playerIndex = player.getIndex();
	int currentRound = game.getCurrentRound();
	if (player.getPosition() == map.getStartPosition(playerIndex))
	buttonManager.addButton(Button(config.getButtonText("start_planning_route"), font), [&game] { game.getCurrentPlayer().startRoutePlanning(); });
	if (player.hasRoute() && player.getStamina() > 0)
	buttonManager.addButton(Button(config.getButtonText("start_moving"), font), [&player] { player.setState(PlayerStateType::MOVING); });
	if (!government.getProposals().empty() && currentRound % 10 == 0)
		buttonManager.addButton(Button(config.getButtonText("vote_and_end_turn"), font), [&player] { player.setState(PlayerStateType::VOTING); });
	else buttonManager.addButton(Button(config.getButtonText("end_turn"), font), [&game] {game.endTurn(); });
}
void IdleState::exit(Game& game) {
	game.getButtonManager().clear();
}
void IdleState::handleInput(Game& game, std::optional<sf::Event> event) {

}
void IdleState::update(Game& game) {
}
void MovingState::enter(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	sf::Font& font = game.getRenderer().getFont();
	GameConfig& config = GameConfig::getInstance();
	Player& player = game.getCurrentPlayer();
	Map& map = game.getMap();
	Tile& tile = map.getTile(player.getPosition());
	RoadType road = tile.getRoadType();
	RailwayType railway = tile.getRailwayType();
	game.highlightRoute(player.getIndex());
	switch (railway) {
	case RailwayType::HIGH_SPEED_RAILWAY:
		buttonManager.addButton(Button(config.getButtonText("dice4"), font), [&game] { game.handleMoving(4); });
		[[fallthrough]];
	case RailwayType::RAILWAY:
		buttonManager.addButton(Button(config.getButtonText("dice3"), font), [&game] { game.handleMoving(3); });
		break;
	}
	switch (road) {
	case RoadType::MOTORWAY:
		buttonManager.addButton(Button(config.getButtonText("dice2"), font), [&game] { game.handleMoving(2); });
		[[fallthrough]];
	case RoadType::HIGHWAY:
		buttonManager.addButton(Button(config.getButtonText("dice1"), font), [&game] { game.handleMoving(1); });
		break;
	}
	buttonManager.addButton(Button(config.getButtonText("dice0"), font), [&game] { game.handleMoving(0); });
	buttonManager.addButton(Button(config.getButtonText("cancel_moving"), font), [&player] { player.setState(PlayerStateType::IDLE); });
}
void MovingState::exit(Game& game) {
	game.getButtonManager().clear();
	game.getMap().resetAllTileState();
}
void MovingState::handleInput(Game& game, std::optional<sf::Event> event) {

}
void MovingState::update(Game& game) {
}
void PlanningRouteState::enter(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	GameConfig& config = GameConfig::getInstance();
	sf::Font& font = game.getRenderer().getFont();
	Player& player = game.getCurrentPlayer();
	buttonManager.addButton(Button(config.getButtonText("cancel_route_planning"), font), [&player] { player.cancelRoutePlanning(); });
	game.setTileCallback([&player](sf::Vector2i pos) { player.addTileToRoute(pos); });
}
void PlanningRouteState::exit(Game& game) {
	game.getButtonManager().clear();
	game.setTileCallback(nullptr); // 清除回调函数
}
void PlanningRouteState::handleInput(Game& game, std::optional<sf::Event> event) {

}
void PlanningRouteState::update(Game& game) {
	game.highlightRoute(game.getCurrentPlayer().getIndex());
}
void InteractingWithTileState::enter(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	GameConfig& config = GameConfig::getInstance();
	sf::Font& font = game.getRenderer().getFont();
	Player& player = game.getCurrentPlayer();
	Map& map = game.getMap();
	Tile& tile = map.getTile(player.getPosition());
	int playerIndex = player.getIndex();
	RoadType road = tile.getRoadType();
	RailwayType railway = tile.getRailwayType();
	int ownerIndex = tile.getOwner();
	BuildingType buildingType = tile.getBuilding(0).getType();
	bool shouldAddIdleButton = false;
	if (ownerIndex == -1 && buildingType != BuildingType::GOVERNMENT) {
		if (player.getMoney() >= tile.getPrice())
		buttonManager.addButton(Button(config.getButtonText("add_tile"), font), [&player, &tile] { player.addTile(tile); });
		shouldAddIdleButton = true;
	}
	else if (ownerIndex == playerIndex) {
		shouldAddIdleButton = true;
		if (road != RoadType::MOTORWAY)
		{
			int nextRoadCost = config.getRoadCost(static_cast<RoadType>(static_cast<int>(road) + 1));
			if (player.getMoney() >= nextRoadCost)
			buttonManager.addButton(Button(config.getButtonText("add_road"), font), [&player, &tile] { player.addRoadToTile(tile); });
		}
		if (railway != RailwayType::HIGH_SPEED_RAILWAY)
		{
			int nextRailwayCost = config.getRailwayCost(static_cast<RailwayType>(static_cast<int>(railway) + 1));
			if (player.getMoney() >= nextRailwayCost)
			buttonManager.addButton(Button(config.getButtonText("add_railway"), font), [&player, &tile] { player.addRailwayToTile(tile); });
		}
		if (tile.getBuilding(2).getType() == BuildingType::EMPTY)
			buttonManager.addButton(Button(config.getButtonText("construct_building"), font), [&player] { player.setState(PlayerStateType::CONSTRUCTING_BUILDING); });
	}
	if (buildingType != BuildingType::EMPTY) {
		buttonManager.addButton(Button(config.getButtonText("interact_with_building"), font), [&player] { player.setState(PlayerStateType::INTERACTING_WITH_BUILDING); });
	}
	else shouldAddIdleButton = true;
	if (shouldAddIdleButton)
		buttonManager.addButton(Button(config.getButtonText("back_to_idle"), font), [&player] {
		    player.setState(PlayerStateType::IDLE);
		});
}
void InteractingWithTileState::exit(Game& game) {
	game.getButtonManager().clear();
}
void InteractingWithTileState::handleInput(Game& game, std::optional<sf::Event> event) {

}
void InteractingWithTileState::update(Game& game) {
}
void ConstructingBuildingState::enter(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	sf::Font& font = game.getRenderer().getFont();
	GameConfig& config = GameConfig::getInstance();
	Player& player = game.getCurrentPlayer();
	Map& map = game.getMap();
	Tile& tile = map.getTile(player.getPosition());
	selectedBuildingLevel = tile.matchBuildingLevel();
	selectedBuildingCategory = config.buildingTypeToCategory(tile.getBuilding(0).getType());
	if (selectedBuildingCategory == BuildingCategory::EMPTY)
	for (int i = 3; i < static_cast<int>(BuildingCategory::COUNT); ++i) {
		BuildingCategory category = static_cast<BuildingCategory>(i);
		buttonManager.addButton(Button(config.buildingCategoryToWstring(category), font), [this, &config, &game, &player, &buttonManager, category] {
			selectedBuildingCategory = category;
			selectedBuildingTypes = config.getBuildingTypesByCategoryAndLevel(selectedBuildingCategory, selectedBuildingLevel);
			addBuildingButtons(game);
			sf::Font& font = game.getRenderer().getFont();
			buttonManager.addButton(Button(config.getButtonText("return"), font), [&player] {
				player.setState(PlayerStateType::CONSTRUCTING_BUILDING);
			});
		});
	}
	else {
		selectedBuildingTypes = config.getBuildingTypesByCategoryAndLevel(selectedBuildingCategory, selectedBuildingLevel);
		addBuildingButtons(game);
	}
}
void ConstructingBuildingState::exit(Game& game) {
	game.getButtonManager().clear();
	selectedBuildingCategory = BuildingCategory::EMPTY;
	selectedBuildingTypes.clear();
	selectedBuildingLevel = 0;
	game.getRenderer().showAmusementTicket(L"", AmusementTicket());
	Renderer& renderer = game.getRenderer();
	renderer.showBuildingsInfo(std::vector<BuildingType>());
}
void ConstructingBuildingState::handleInput(Game& game, std::optional<sf::Event> event) {
}
void ConstructingBuildingState::update(Game& game) {
}
void ConstructingBuildingState::addBuildingButtons(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	sf::Font& font = game.getRenderer().getFont();
	Renderer& renderer = game.getRenderer();
	GameConfig& config = GameConfig::getInstance("config/game_config.json", "config/game_texts.json");
	Player& player = game.getCurrentPlayer();
	Tile& tile = game.getMap().getTile(player.getPosition());
	AmusementTicket& builtAmusementBuildings = game.getBuiltAmusementBuildings();
	if (selectedBuildingCategory == BuildingCategory::AMUSEMENT)
	{
		renderer.showAmusementTicket(L"已建造过的游乐类建筑", builtAmusementBuildings);
	}
	buttonManager.clear();
	for (size_t i = 0; i < selectedBuildingTypes.size(); ++i) {
		const BuildingType& type = selectedBuildingTypes[i];
		if (hasStamp(builtAmusementBuildings, type)) continue;
		int cost = config.getBuildingConfig(type).defaultCost;
		LicenseType license = static_cast<LicenseType>(selectedBuildingLevel);
		if (player.getMoney() >= cost && player.hasLicense(license)) {
			buttonManager.addButton(Button(config.buildingTypeToWstring(type), font), [this, &tile, &player, &builtAmusementBuildings, cost, type, license] {
				tile.setBuildingType(selectedBuildingLevel, type);
				stampAmusementTicket(builtAmusementBuildings, type);
				player.setMoney(player.getMoney() - cost);
				player.consumeLicense(license);
				player.setState(PlayerStateType::IDLE);
		    });
		}
	}
	renderer.showBuildingsInfo(selectedBuildingTypes);
	buttonManager.addButton(Button(L"取消建造", font), [&player] {
		player.setState(PlayerStateType::IDLE);
	});
	buttonManager.addButton(Button(L"回到与地块交互", font), [&player] {
		player.setState(PlayerStateType::INTERACTING_WITH_TILE);
	});
}
void InteractingWithBuildingState::enter(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	GameConfig& config = GameConfig::getInstance();
	sf::Font& font = game.getRenderer().getFont();
	Player& player = game.getCurrentPlayer();
	Map& map = game.getMap();
	Tile& tile = map.getTile(player.getPosition());
	int playerIndex = player.getIndex();
	int ownerIndex = tile.getOwner();
	for (int i = 0; i < 3; i++)
	{
		tile.getBuilding(i).addEntranceButton(game);
	}
	if (playerIndex == ownerIndex || playerIndex == -1 || !buttonManager.hasButtons()) {
		buttonManager.addButton(Button(config.getButtonText("back_to_idle"), font), [&player] {
			player.setState(PlayerStateType::IDLE);
		});
	}
	buttonManager.addButton(Button(config.getButtonText("back_to_tile"), font), [&player] {
		player.setState(PlayerStateType::INTERACTING_WITH_TILE);
		});
	if (config.buildingTypeToCategory(tile.getBuilding(0).getType()) == BuildingCategory::AMUSEMENT && player.hasItem(ItemType::AMUSEMENT_TICKET))
		game.getRenderer().showAmusementTicket(player.getName() + L"的游乐票", player.getAmusementTicket());
}
void InteractingWithBuildingState::exit(Game& game)
{
	Map& map = game.getMap();
	Player& player = game.getCurrentPlayer();
	game.getButtonManager().clear();
	Tile& tile = map.getTile(player.getPosition());
	for (int i = 0; i < 3; i++)
	{
		tile.getBuilding(i).exit(game);
	}
	game.getRenderer().showAmusementTicket(L"", AmusementTicket());
}
void InteractingWithBuildingState::handleInput(Game& game, std::optional<sf::Event> event)
{

}
void InteractingWithBuildingState::update(Game& game)
{
	Player& player = game.getCurrentPlayer();
	Tile& tile = game.getMap().getTile(player.getPosition());
	if (tile.getBuilding(0).getType() == BuildingType::GOVERNMENT)
	{
		GovernmentBuilding& governmentBuilding = dynamic_cast<GovernmentBuilding&>(tile.getBuilding(0));
		game.getRenderer().showProposal(governmentBuilding.getCurrentProposal(), game.getMap());
	}
}
void StayingState::enter(Game& game)
{
	ButtonManager& buttonManager = game.getButtonManager();
	GameConfig& config = GameConfig::getInstance();
	sf::Font& font = game.getRenderer().getFont();
	Player& player = game.getCurrentPlayer();
	Government& government = game.getGovernment();
	int currentRound = game.getCurrentRound();
	if (!government.getProposals().empty() && currentRound % 10 == 0)
		buttonManager.addButton(Button(config.getButtonText("vote_and_end_turn"), font), [&player] { player.setState(PlayerStateType::VOTING); });
	else buttonManager.addButton(Button(config.getButtonText("end_turn"), font), [&game] {game.endTurn(); });
}
void StayingState::exit(Game& game) {
	game.getButtonManager().clear();
}
void StayingState::handleInput(Game& game, std::optional<sf::Event> event) {
}
void StayingState::update(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	if (!buttonManager.hasButtons())
		buttonManager.addButton(Button(L"结束回合", game.getRenderer().getFont()), [&game] {game.endTurn(); });
}
void BankruptState::enter(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	GameConfig& config = GameConfig::getInstance();
	sf::Font& font = game.getRenderer().getFont();
	buttonManager.addButton(Button(config.getButtonText("end_turn"), font), [&game] { game.endTurn(); });
}
void BankruptState::exit(Game& game) {
	game.getButtonManager().clear();
}
void BankruptState::handleInput(Game& game, std::optional<sf::Event> event) {
}
void BankruptState::update(Game& game) {
}
void VotingState::enter(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	GameConfig& config = GameConfig::getInstance();
	Government& government = game.getGovernment();
	Renderer& renderer = game.getRenderer();
	sf::Font& font = renderer.getFont();
	auto& proposals = government.getProposals();
	auto& proposal = proposals[selectedProposalIndex];
	renderer.showProposal(proposal, game.getMap());
	buttonManager.addButton(Button(config.getButtonText("vote_yes"), font), [this, &proposals, &game]{
		proposals[selectedProposalIndex].voteYes++;
		handleNextProposal(game);
	});
	buttonManager.addButton(Button(config.getButtonText("vote_no"), font), [this, &proposals, &game] {
		proposals[selectedProposalIndex].voteYes++;
		handleNextProposal(game);
	});
	buttonManager.addButton(Button(config.getButtonText("abstain_vote"), font), [this, &game] {
		handleNextProposal(game);
	});
}
void VotingState::handleNextProposal(Game& game) {
	selectedProposalIndex++;
	ButtonManager& buttonManager = game.getButtonManager();
	Government& government = game.getGovernment();
	Renderer& renderer = game.getRenderer();
	Player& player = game.getCurrentPlayer();
	sf::Font& font = renderer.getFont();
	auto& proposals = government.getProposals();
	auto& proposal = proposals[selectedProposalIndex];
	renderer.showProposal(proposal, game.getMap());
	if (selectedProposalIndex >= proposals.size())
	{
		player.setState(PlayerStateType::IDLE);
		game.endTurn();
		if (game.getCurrentPlayer().getIndex() == 0)
		{
			government.setProposalAccepted(game);
			government.executeProposals(game);
		}
	}
	else renderer.showProposal(proposal, game.getMap());
}
void VotingState::exit(Game& game) {
	game.getButtonManager().clear();
	game.getRenderer().showProposal(Proposal(), game.getMap());
}
void VotingState::handleInput(Game& game, std::optional<sf::Event> event) {

}
void VotingState::update(Game& game) {
}