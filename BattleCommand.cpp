#include "BattleCommand.hpp"

void BattleCommand::execute(const std::vector<std::string> &arguments)
{
	if (arguments.size() != 2)
	{
		game_->printMsg("E_INVALID_PARAM_COUNT");
		return;
	}

	static const std::regex slot_regex(R"(O?(F|B)[1-7])");

	Player &player = game_->currentPlayer();
	Board &board = game_->board();

	std::string field_slot_str = Utils::stringToUpper(arguments[0]);
	std::string battle_slot_str = Utils::stringToUpper(arguments[1]);

	bool is_opponent_side_field = field_slot_str[0] == 'O';	 // 'O' = gegnerisch
	char row_field = field_slot_str[is_opponent_side_field]; // 'F' oder 'B'
	int slot_index_field = field_slot_str.back() - '0';			 // 1‑7 als int

	bool is_opponent_side_battle = battle_slot_str[0] == 'O';		// 'O' = gegnerisch
	char row_battle = battle_slot_str[is_opponent_side_battle]; // 'F' oder 'B'
	int slot_index_battle = battle_slot_str.back() - '0';				// 1‑7 als int

	if (!std::regex_match(field_slot_str, slot_regex) || !std::regex_match(battle_slot_str, slot_regex))
	{
		game_->printMsg("E_INVALID_SLOT");
		return;
	}

	if (is_opponent_side_field || row_field == 'B')
	{
		game_->printMsg("E_NOT_IN_FIELD");
		return;
	}

	if (!board.hasCreature(player.getID(), slot_index_field, ZoneType::Field))
	{
		game_->printMsg("E_FIELD_EMPTY");
		return;
	}

	bool entered_same_round = board.enteredOnSameRound(player.getID(), slot_index_field, ZoneType::Field, game_->getCurrRound());
	bool has_haste = board.creatureHasTrait(player.getID(), slot_index_field, ZoneType::Field, "H");

	if (entered_same_round && !has_haste)
	{
		game_->printMsg("E_CREATURE_CANNOT_BATTLE");
		return;
	}

	if (is_opponent_side_battle || row_battle == 'F')
	{
		game_->printMsg("E_NOT_IN_BATTLE");
		return;
	}

	if (board.hasCreature(player.getID(), slot_index_battle, ZoneType::Battle))
	{
		game_->printMsg("E_BATTLE_OCCUPIED");
		return;
	}

	board.moveCreatureToBattle(player.getID(), slot_index_field, slot_index_battle);
	if (entered_same_round && has_haste)
	{
		game_->printMsg("I_HASTE");
	}

	player.disableCanRedraw();
}
