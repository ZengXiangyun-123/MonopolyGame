#include "Building.h"
#include "GameConfig.h"
#include "Player.h"
#include "Game.h"
Building::Building(BuildingType type) : type(type){
	auto& config = GameConfig::getInstance();
    auto buildingConfig = config.getBuildingConfig(type);
	name = config.buildingTypeToWstring(type);
	level = buildingConfig.defaultLevel;
	cost = buildingConfig.defaultCost;
	income = buildingConfig.defaultIncome;
}
AmusementBuilding::AmusementBuilding(BuildingType type) : Building(type) {
	auto config = GameConfig::getInstance("config/game_config.json", "config/game_texts.json").getBuildingConfig(type);
	duration = config.defaultDuration;
}
void AmusementBuilding::addEntranceButton(Game& game) {
	Map& map = game.getMap();
	Player& player = game.getCurrentPlayer();
	Tile& tile = map.getTile(player.getPosition());
	ButtonManager& buttonManager = game.getButtonManager();
	sf::Font& font = game.getRenderer().getFont();
	GameConfig& config = GameConfig::getInstance("config/game_config.json", "config/game_texts.json");
	int ticketPrice = config.getItemPrice(ItemType::AMUSEMENT_TICKET);
	if (player.hasItem(ItemType::AMUSEMENT_TICKET)) {
		if (tile.getOwner() >= 0 || player.getMoney() >= getIncome())
			buttonManager.addButton(Button(L"游玩" + getName(), font), [this, &game, &player, &tile] {
			Player& owner = game.getPlayer(tile.getOwner());
			stampAmusementTicket(player.getAmusementTicket(), getType());
			player.setState(PlayerStateType::STAYING); // 设置玩家状态为停留
			player.setRemainingTurns(duration); // 设置停留回合数
			player.payToOwner(getIncome(), tile.getOwner()); // 支付游乐设施费用给建筑所有者
				});
	}
	else if (tile.getOwner() >= 0 || player.getMoney() >= ticketPrice)
		buttonManager.addButton(Button(config.getButtonText("buy_ticket"), font), [ticketPrice, &player, &tile] {
			player.payToOwner(ticketPrice, tile.getOwner());
			player.addItem(ItemType::AMUSEMENT_TICKET);
			std::cout << "购买游乐设施门票成功\n";
		});
}
void GovernmentBuilding::exit(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	Government& government = game.getGovernment();
	Renderer& renderer = game.getRenderer();
	buttonManager.clear();
	game.setTileCallback(nullptr); // 清除地块回调
	currentProposal = government.createProposal(ProposalType::EMPTY); // 初始化当前提案
	selectedBuildingCategory = BuildingCategory::EMPTY; // 初始化选中的建筑类别
	selectedBuildingTypes.clear(); // 清空选中的建筑类型
	renderer.showAmusementTicket(L"", AmusementTicket());
	renderer.showProposal(currentProposal, game.getMap());
	renderer.showBuildingsInfo(std::vector<BuildingType>());
	game.getMap().resetAllTileState();
}
void GovernmentBuilding::addEntranceButton(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	sf::Font& font = game.getRenderer().getFont();
	Player& player = game.getCurrentPlayer();
	LicenseType license = static_cast<LicenseType>(getLevel());
	GameConfig& config = GameConfig::getInstance();
	Government& government = game.getGovernment();
	currentProposal = government.createProposal(ProposalType::EMPTY); // 初始化当前提案
	selectedBuildingCategory = BuildingCategory::EMPTY; // 初始化选中的建筑类别
	selectedBuildingTypes.clear(); // 清空选中的建筑类型
	game.setTileCallback(nullptr); // 清除地块回调
	switch (getLevel())
	{
		case 0:
		buttonManager.addButton(Button(config.getButtonText("submit_proposal"), font), [this, &game] {
			addSubmittingProposalButton(game);
		});
		break;
		case 1:
		case 2:
			if (player.getMoney() >= getCost())
				buttonManager.addButton(Button(L"购买" + config.licenseTypeToWstring(license), font), [this, &player, &license] {
				player.payToGovernment(getCost());
				player.addLicense(license);
				});
	}
}
void GovernmentBuilding::addSubmittingProposalButton(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	GameConfig& config = GameConfig::getInstance("config/game_config.json", "config/game_texts.json");
	sf::Font& font = game.getRenderer().getFont();
	buttonManager.clear();
	buttonManager.addButton(Button(config.getButtonText("building_proposal"), font), [this, &game] {
		startBuildingProposal(game);
	});
	buttonManager.addButton(Button(config.getButtonText("road_proposal"), font), [this, &game] {
		startRoadProposal(game);
	});
	buttonManager.addButton(Button(config.getButtonText("railway_proposal"), font), [this, &game] {
		startRailwayProposal(game);
	});
	buttonManager.addButton(Button(config.getButtonText("tax_rate_proposal"), font), [this, &game] {
		startTaxRateProposal(game);
	});
}
void GovernmentBuilding::startBuildingProposal(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	currentProposal.type = ProposalType::BUILDING;
	setTileBlocked(game);
	buttonManager.clear();
	game.setTileCallback([this, &game, &buttonManager](sf::Vector2i tilePos) {
		Tile& tile = game.getMap().getTile(tilePos);
		GameConfig& config = GameConfig::getInstance();
		sf::Font& font = game.getRenderer().getFont();
		if (tile.getTileState() == TileState::BLOCKED)
		{
			std::cout <<"该地块已被其他提案选中" << std::endl;
			return;
		}
		if (tile.getOwner() != -1)
		{
			std::cout << "该地块不是公有的，无法提交提案" << std::endl;
			return;
		}
		if (!currentProposal.positions.empty())
		{
			std::cout << "建筑提案只能选择一格地块" << std::endl;
			return;
		}
		currentProposal.positions.push_back(tilePos);
		currentProposal.level = tile.matchBuildingLevel();
		selectedBuildingCategory = config.buildingTypeToCategory(tile.getBuilding(0).getType());
		if (selectedBuildingCategory == BuildingCategory::EMPTY)
			for (int i = 3; i < static_cast<int>(BuildingCategory::COUNT); ++i) {
				BuildingCategory category = static_cast<BuildingCategory>(i);
				buttonManager.addButton(Button(config.buildingCategoryToWstring(category), font), [this, &config, &game, &buttonManager, category] {
					selectedBuildingCategory = category;
					selectedBuildingTypes = config.getBuildingTypesByCategoryAndLevel(selectedBuildingCategory, currentProposal.level);
					addBuildingButtons(game);
					sf::Font& font = game.getRenderer().getFont();
				});
			}
		else {
			selectedBuildingTypes = config.getBuildingTypesByCategoryAndLevel(selectedBuildingCategory, currentProposal.level);
			addBuildingButtons(game);
		}
		});
}
void GovernmentBuilding::startRoadProposal(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	GameConfig& config = GameConfig::getInstance();
	Player& player = game.getCurrentPlayer();
	currentProposal.type = ProposalType::ROAD;
	setTileBlocked(game);
	buttonManager.clear();
	game.setTileCallback([this, &game, &buttonManager, &player, &config](sf::Vector2i tilePos) {
		Tile& tile = game.getMap().getTile(tilePos);
		sf::Font& font = game.getRenderer().getFont();
		if (tile.getTileState() == TileState::BLOCKED)
		{
			std::cout << "该地块已被其他提案选中" << std::endl;
			return;
		}
		if (tile.getOwner() != -1)
		{
			std::cout << "该地块不是公有的，无法提交提案" << std::endl;
			return;
		}
		if (tile.getRoadType() == RoadType::MOTORWAY)
		{
			std::cout << "该地块公路为最高级，无法提交提案" << std::endl;
			return;
		}
		if (std::find(currentProposal.positions.begin(), currentProposal.positions.end(), tilePos) != currentProposal.positions.end())
		{
			std::cout << "该地块已被选择" << std::endl;
			return;
		}
		if (!currentProposal.positions.empty()) {
			auto& last = currentProposal.positions.back();
			auto neighbors = game.getMap().getNeighbors(last);
			if (std::find(neighbors.begin(), neighbors.end(), tilePos) == neighbors.end()) {
				std::cout << "公路提案必须连续相邻" << std::endl;
				return;
			}
		}
		int cost = GameConfig::getInstance("config/game_config.json", "config/game_texts.json").getRoadCost(static_cast<RoadType>(static_cast<int>(tile.getRoadType()) + 1));
		if (game.getGovernment().getMoney() < currentProposal.totalCost + cost) {
			std::cout << "政府资金不足，无法继续添加公路" << std::endl;;
			return;
		}
		currentProposal.totalCost += cost;
		currentProposal.positions.push_back(tilePos);
		buttonManager.clear();
		buttonManager.addButton(Button(config.getButtonText("submit_proposal"), font), [this, &game, &player] {
			game.getGovernment().addProposal(currentProposal);
			player.setState(PlayerStateType::IDLE);
		});
		buttonManager.addButton(Button(L"回到市政府入口", font), [this, &game] {
			Player& player = game.getCurrentPlayer();
			player.setState(PlayerStateType::INTERACTING_WITH_BUILDING);
		});
	});
}
void GovernmentBuilding::startRailwayProposal(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	GameConfig& config = GameConfig::getInstance();
	Player& player = game.getCurrentPlayer();
	currentProposal.type = ProposalType::RAILWAY;
	setTileBlocked(game);
	buttonManager.clear();
	game.setTileCallback([this, &game, &buttonManager, &player, &config](sf::Vector2i tilePos) {
		Tile& tile = game.getMap().getTile(tilePos);
		sf::Font& font = game.getRenderer().getFont();
		if (tile.getTileState() == TileState::BLOCKED)
		{
			std::cout << "该地块已被其他提案选中" << std::endl;
			return;
		}
		if (tile.getOwner() != -1)
		{
			std::cout << "该地块不是公有的，无法提交提案" << std::endl;
			return;
		}
		if (tile.getRailwayType() == RailwayType::HIGH_SPEED_RAILWAY)
		{
			std::cout << "该地块铁路为最高级，无法提交提案" << std::endl;
			return;
		}
		if (std::find(currentProposal.positions.begin(), currentProposal.positions.end(), tilePos) != currentProposal.positions.end())
		{
			std::cout << "该地块已被选择" << std::endl;
			return;
		}
		if (!currentProposal.positions.empty()) {
			auto& last = currentProposal.positions.back();
			auto neighbors = game.getMap().getNeighbors(last);
			if (std::find(neighbors.begin(), neighbors.end(), tilePos) == neighbors.end()) {
				std::cout << "铁路提案必须连续相邻" << std::endl;
				return;
			}
		}
		int cost = GameConfig::getInstance("config/game_config.json", "config/game_texts.json").getRailwayCost(static_cast<RailwayType>(static_cast<int>(tile.getRailwayType()) + 1));
		if (game.getGovernment().getMoney() < currentProposal.totalCost + cost) {
			std::cout << "政府资金不足，无法继续添加铁路" << std::endl;;
			return;
		}
		currentProposal.totalCost += cost;
		currentProposal.positions.push_back(tilePos);
		buttonManager.clear();
		buttonManager.addButton(Button(config.getButtonText("submit_proposal"), font), [this, &game, &player] {
			game.getGovernment().addProposal(currentProposal);
			player.setState(PlayerStateType::IDLE);
		});
		buttonManager.addButton(Button(L"回到市政府入口", font), [this, &game] {
			Player& player = game.getCurrentPlayer();
			player.setState(PlayerStateType::INTERACTING_WITH_BUILDING);
		});
	});
}
void GovernmentBuilding::startTaxRateProposal(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	sf::Font& font = game.getRenderer().getFont();
	Player& player = game.getCurrentPlayer();
	currentProposal.type = ProposalType::TAX_RATE;
	buttonManager.clear();
	GameConfig& config = GameConfig::getInstance("config/game_config.json", "config/game_texts.json");
	Government& government = game.getGovernment();
	double currentRate = government.getTaxRate();
	std::vector<double> possibleRates = { 0.05, -0.05 };
	for (double rate : possibleRates) {
		buttonManager.addButton(Button(config.getButtonText("tax_rate_change") + std::to_wstring(static_cast<int>(rate * 100)) + L"%", font), [this, &government, &player, rate] {
			currentProposal.taxRate = rate;
			government.addProposal(currentProposal);
			player.setState(PlayerStateType::IDLE);
		});
	}
	buttonManager.addButton(Button(config.getButtonText("cancel_proposal"), font), [this, &game] {
		game.getCurrentPlayer().setState(PlayerStateType::IDLE);
	});
	buttonManager.addButton(Button(L"回到市政府入口", font), [this, &game] {
		Player& player = game.getCurrentPlayer();
		player.setState(PlayerStateType::INTERACTING_WITH_BUILDING);
	});
}
void GovernmentBuilding::addBuildingButtons(Game& game) {
	ButtonManager& buttonManager = game.getButtonManager();
	sf::Font& font = game.getRenderer().getFont();
	Renderer& renderer = game.getRenderer();
	GameConfig& config = GameConfig::getInstance();
	Government& government = game.getGovernment();
	Player& player = game.getCurrentPlayer();
	Tile& tile = game.getMap().getTile(currentProposal.positions[0]);
	AmusementTicket& builtAmusementBuildings = game.getBuiltAmusementBuildings();
	if (selectedBuildingCategory == BuildingCategory::AMUSEMENT)
	{
		renderer.showAmusementTicket(L"已建造过的游乐类建筑", builtAmusementBuildings);
	}
	buttonManager.clear();
	for (size_t i = 0; i < selectedBuildingTypes.size(); ++i) {
		const BuildingType& type = selectedBuildingTypes[i];
		int cost = config.getBuildingConfig(type).defaultCost;
		if (government.getMoney() >= cost && !hasStamp(builtAmusementBuildings, type)) {
			buttonManager.addButton(Button(config.buildingTypeToWstring(type), font), [this, &tile, &government, &player, cost, type] {
				currentProposal.buildingType = type;
				currentProposal.totalCost = cost;
				government.addProposal(currentProposal);
				player.setState(PlayerStateType::IDLE);
			});
		}
	}
	renderer.showBuildingsInfo(selectedBuildingTypes);
	buttonManager.addButton(Button(config.getButtonText("cancel_proposal"), font), [&player] {
		player.setState(PlayerStateType::IDLE);
	});
	buttonManager.addButton(Button(L"回到市政府入口", font), [this, &game] {
		Player& player = game.getCurrentPlayer();
		player.setState(PlayerStateType::INTERACTING_WITH_BUILDING);
	});
}
void GovernmentBuilding::setTileBlocked(Game& game) const {
	auto& proposals = game.getGovernment().getProposals();
	for (const auto& proposal : proposals) {
		if (proposal.type == currentProposal.type) {
			for (const auto& pos : proposal.positions) {
				game.getMap().getTile(pos).setTileState(TileState::BLOCKED);
			}
		}
	}
}
void StartBuilding::addEntranceButton(Game& game) {
	Map& map = game.getMap();
	ButtonManager& buttonManager = game.getButtonManager();
	GameConfig& config = GameConfig::getInstance();
	sf::Font& font = game.getRenderer().getFont();
	Player& player = game.getCurrentPlayer();
	Player& owner = game.getPlayer(map.getTile(player.getPosition()).getOwner());
	if (player.getIndex() != owner.getIndex())
		buttonManager.addButton(Button(config.getButtonText("pay"), font), [this, &player, &owner] {
		player.payToPlayer(owner, getIncome(), true);
		});
}