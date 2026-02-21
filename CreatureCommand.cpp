#include "CreatureCommand.hpp"
#include "Game.hpp"
#include <regex>
#include <memory>
#include <iostream>

void CreatureCommand::execute(const std::vector<std::string> &arguments)
{
    if (arguments.size() != 2)
    {
        game_->printMsg("E_INVALID_PARAM_COUNT");
        return;
    }

    static const std::regex slot_regex(R"(O?(F|B)[1-7])"); 

    Player& player = game_->currentPlayer();
    Board&  board  = game_->board();

    std::string hand_card_id = Utils::stringToUpper(arguments[0]);
    std::string slot_str    = Utils::stringToUpper(arguments[1]);
    
    bool opponent_side = slot_str[0] == 'O';      // 'O' = gegnerisch
    char row          = slot_str[ opponent_side ]; // 'F' oder 'B'
    int  index        = slot_str.back() - '0';    // 1‑7 als int


    if (!game_->cardsConfig().exists(hand_card_id))
    {
        game_->printMsg("E_INVALID_CARD");
        return;
    }

    if (!std::regex_match(slot_str, slot_regex))
    {
        game_->printMsg("E_INVALID_SLOT");
        return;
    }
    
    int hand_idx = -1;
    for (std::size_t i = 0; i < player.getHand().size(); ++i) 
    {
        if (player.getHand().at(i)->getId() == hand_card_id) 
        {
            hand_idx = static_cast<int>(i);        
            break;
        }
    }
    if (hand_idx == -1) 
    {
        game_->printMsg("E_NOT_IN_HAND");
        return;
    }

    auto card = player.getHand().at(hand_idx);

    if (card->getType() != CardType::Creature)
    {
        game_->printMsg("E_NOT_CREATURE");
        return;
    }
    
    if (opponent_side || row == 'B')
    {
        game_->printMsg("E_NOT_IN_FIELD");
        return;
    }

    if (board.hasCreature(player.getID(), index, ZoneType::Field))
    {
        game_->printMsg("E_FIELD_OCCUPIED");
        return;
    }

    if (player.getCurrentMana() < card->getManaCost())
    {
        game_->printMsg("E_NOT_ENOUGH_MANA");
        return;
    }

    auto creature = std::static_pointer_cast<CreatureCard>(
                    player.getHand().popAt(hand_idx));

    creature->resetToBase();
    creature->setCardsFirstRound(game_->getCurrRound());

    board.placeCreature(player.getPlayerId(), ZoneType::Field, index, creature);

    player.setCurrentMana(player.getCurrentMana() - creature->getManaCost());

    game_->printMsg("I_" + creature->getId());

    player.disableCanRedraw();
}
