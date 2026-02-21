#include "DoneCommand.hpp"
#include "Game.hpp"

void DoneCommand::execute(const std::vector<std::string> &arguments)
{
    if (!arguments.empty())
    {
        game_->printMsg("E_INVALID_PARAM_COUNT");
        return;
    }

    Player &player = game_->currentPlayer();
    Board &board = game_->board();

    const bool odd_round = (game_->getCurrRound() % 2) == 1;

    for (int battle_slot = 1; battle_slot <= 7; ++battle_slot)
    {
        if (!board.hasCreature(player.getID(), battle_slot, ZoneType::Battle))
        {
            continue;
        }

        std::shared_ptr<CreatureCard> creature =
            std::dynamic_pointer_cast<CreatureCard>(board.slot(player, ZoneType::Battle, battle_slot).card());

        if (odd_round &&
            creature->getHealth() < creature->getBaseHealth() &&
            creature->hasTrait("R"))
        {
            creature->setHealth(creature->getBaseHealth());
            game_->printMsg("I_REGENERATE");
        }

        if (creature->hasTrait("P"))
        {
            creature->setHealth(creature->getHealth() - 1);
            game_->printMsg("I_POISONED");

            if (creature->getHealth() <= 0)
            {
                game_->moveToGraveyard(player, battle_slot, ZoneType::Battle);
            }
        }
    }

    for (int field_slot = 1; field_slot <= 7; ++field_slot)
    {
        if (!board.hasCreature(player.getID(), field_slot, ZoneType::Field))
        {
            continue;
        }

        std::shared_ptr<CreatureCard> creature =
            std::dynamic_pointer_cast<CreatureCard>(board.slot(player, ZoneType::Field, field_slot).card());

        if (odd_round &&
            creature->getHealth() < creature->getBaseHealth() &&
            creature->hasTrait("R"))
        {
            creature->setHealth(creature->getBaseHealth());
            game_->printMsg("I_REGENERATE");
        }

        if (creature->hasTrait("P"))
        {
            creature->setHealth(creature->getHealth() - 1);
            game_->printMsg("I_POISONED");

            if (creature->getHealth() <= 0)
            {
                game_->moveToGraveyard(player, field_slot, ZoneType::Field);
            }
        }
    }

    if (game_->getBoardPrint())
    {
        board.printBoard(game_->defender(), game_->attacker());
    }

    player.disableCanRedraw();
}
