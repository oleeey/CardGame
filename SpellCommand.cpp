#include "SpellCommand.hpp"
#include "Game.hpp"
#include <regex>
#include <memory>
#include <iostream>
#include <cmath>

void SpellCommand::execute(const std::vector<std::string> &arguments)
{
  if (arguments.size() == 0)
  {
    game_->printMsg("E_MISSING_CARD");
    return;
  }

  Board &board = game_->board();
  Player &player = game_->currentPlayer();
  Player &other_player = (player.getPlayerId() == game_->player1().getPlayerId() ? game_->player2() : game_->player1());

  std::string hand_card_id = Utils::stringToUpper(arguments[0]);

  if (!game_->cardsConfig().exists(hand_card_id))
  {
    game_->printMsg("E_INVALID_CARD");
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

  if (card->getType() != CardType::Spell)
  {
    game_->printMsg("E_NOT_SPELL");
    return;
  }

  if (player.getCurrentMana() < card->getManaCost())
  {
    game_->printMsg("E_NOT_ENOUGH_MANA");
    return;
  }

  // Card.hpp: mana_cost_ is stored as -1 if it is variable (x)
  if (card->getManaCost() != -1)
  {
    player.setCurrentMana(player.getCurrentMana() - card->getManaCost());
  }

  auto card_ptr = player.getHand().at(hand_idx);
  auto spellCard = std::dynamic_pointer_cast<SpellCard>(card_ptr);

  auto player_id = player.getPlayerId();
  auto other_player_id = other_player.getPlayerId();

  auto type = spellCard->getSpellType();
  if (type == SpellType::General)
  {
    if (arguments.size() != 1)
    {
      game_->printMsg("E_INVALID_PARAM_COUNT_SPELL");
      return;
    }

    if (hand_card_id == "BTLCY")
    {
      board.addTraitsToAllPlayerCreatures(player_id, {"H", "T"});
      board.increaseAllPlayerCreaturesAttack(player_id, 3);
      game_->printMsg("I_BTLCY");
    }

    else if (hand_card_id == "METOR")
    {
      board.damageAllPlayerCreatures(player_id, 3);
      board.damageAllPlayerCreatures(other_player_id, 3);
      game_->printMsg("I_METOR");
    }

    else if (hand_card_id == "FIRBL")
    {
      board.damageAllPlayerCreatures(other_player_id, 2);
      game_->printMsg("I_FIRBL");
    }
    player.getHand().popAt(hand_idx);
  }

  else if (type == SpellType::Target)
  {
    if (arguments.size() != 2)
    {
      game_->printMsg("E_INVALID_PARAM_COUNT_SPELL");
      return;
    }

    static const std::regex slot_regex(R"(O?(F|B)[1-7])");

    std::string target_slot = Utils::stringToUpper(arguments[1]);

    if (!std::regex_match(target_slot, slot_regex))
    {
      game_->printMsg("E_INVALID_SLOT_SPELL");
      return;
    }

    bool is_opponent_side_field = target_slot[0] == 'O';
    char row_field = target_slot[is_opponent_side_field];
    int slot_index_field = target_slot.back() - '0';

    ZoneType target_zone_type = (row_field == 'F') ? ZoneType::Field : ZoneType::Battle;

    auto target_card = board.getTargetCard(player, is_opponent_side_field, target_zone_type, slot_index_field);
    Player &target_player = is_opponent_side_field ? other_player : player;

    if (!target_card)
    {
      game_->printMsg("E_TARGET_EMPTY");
      return;
    }

    if (target_card->getType() != CardType::Creature)
    {
      game_->printMsg("E_NOT_CREATURE");
      return;
    }

    if (hand_card_id == "CLONE")
    {
      int cost = static_cast<int>(std::ceil(target_card->getManaCost() / 2.0));
      player.setCurrentMana(player.getCurrentMana() - cost);

      int slot_id = board.getFreeSlot(player_id, ZoneType::Field);
      if (slot_id)
      {
        auto target_creature = std::dynamic_pointer_cast<CreatureCard>(target_card);
        std::string cost_string = std::to_string(target_creature->getManaCost());

        std::vector<std::string> clone_traits = target_creature->getCurrentTraits();

        auto clone_card = std::make_shared<CreatureCard>(
            target_creature->getId(), target_creature->getName(), cost_string, target_creature->getAttack(), target_creature->getHealth(), clone_traits);

        if (!target_creature->hasTrait("H"))
        {
          clone_card->addTrait("H");
        }
        if (!target_creature->hasTrait("T"))
        {
          clone_card->addTrait("T");
        }

        board.placeCreature(player_id, ZoneType::Field, slot_id, clone_card);
      }
      game_->printMsg("I_CLONE");
    }

    else if (hand_card_id == "CURSE")
    {
      player.setCurrentMana(player.getCurrentMana() - (target_card->getManaCost() + 1));

      auto target_creature = std::dynamic_pointer_cast<CreatureCard>(target_card);

      if (!target_creature->hasTrait("T"))
      {
        target_creature->addTrait("T");
      }

      game_->printMsg("I_CURSE");
    }

    else if (hand_card_id == "SHOCK")
    {
      target_card->setHealth(target_card->getHealth() - 1);
      if (target_card->getHealth() <= 0)
      {
        game_->moveToGraveyard(target_player, slot_index_field, target_zone_type);
      }

      game_->printMsg("I_SHOCK");
    }

    else if (hand_card_id == "MOBLZ")
    {
      auto target_creature = std::dynamic_pointer_cast<CreatureCard>(target_card);

      if (!target_creature->hasTrait("H"))
      {
        target_creature->addTrait("H");
      }
      target_creature->setAttack(target_creature->getAttack() + 1);

      game_->printMsg("I_MOBLZ");
    }

    else if (hand_card_id == "RRUSH")
    {
      auto target_creature = std::dynamic_pointer_cast<CreatureCard>(target_card);

      if (!target_creature->hasTrait("F"))
      {
        target_creature->addTrait("F");
      }
      if (!target_creature->hasTrait("T"))
      {
        target_creature->addTrait("T");
      }

      target_creature->setAttack(target_creature->getAttack() + 2);

      game_->printMsg("I_RRUSH");
    }

    else if (hand_card_id == "SHILD")
    {
      auto target_creature = std::dynamic_pointer_cast<CreatureCard>(target_card);

      target_creature->setHealth(target_creature->getHealth() + 2);

      game_->printMsg("I_SHILD");
    }

    else if (hand_card_id == "AMPUT")
    {
      auto target_creature = std::dynamic_pointer_cast<CreatureCard>(target_card);
      std::vector<std::string> target_traits = target_creature->getCurrentTraits();

      if (!target_traits.empty())
      {
        std::sort(target_traits.begin(), target_traits.end());
        std::string trait_to_remove = target_traits.at(0);

        target_creature->removeTrait(trait_to_remove);

        game_->printMsg("I_AMPUT");
      }
    }

    else if (hand_card_id == "FINAL")
    {
      auto target_creature = std::dynamic_pointer_cast<CreatureCard>(target_card);

      if (!target_creature->hasTrait("B"))
      {
        target_creature->addTrait("B");
      }
      if (!target_creature->hasTrait("H"))
      {
        target_creature->addTrait("H");
      }
      if (!target_creature->hasTrait("T"))
      {
        target_creature->addTrait("T");
      }

      target_creature->setAttack(target_creature->getAttack() + 3);

      game_->printMsg("I_FINAL");
    }

    else if (hand_card_id == "LYLTY")
    {
      auto target_creature = std::dynamic_pointer_cast<CreatureCard>(target_card);

      if (!target_creature->hasTrait("B"))
      {
        target_creature->addTrait("H");
      }

      target_creature->setHealth(target_creature->getHealth() + 1);

      game_->printMsg("I_LYLTY");
    }

    else if (hand_card_id == "ZMBFY")
    {
      auto target_creature = std::dynamic_pointer_cast<CreatureCard>(target_card);

      if (!target_creature->hasTrait("V"))
      {
        target_creature->addTrait("V");
      }
      if (!target_creature->hasTrait("U"))
      {
        target_creature->addTrait("U");
      }

      game_->printMsg("I_ZMBFY");
    }

    else if (hand_card_id == "BLOOD")
    {
      auto target_creature = std::dynamic_pointer_cast<CreatureCard>(target_card);

      if (!target_creature->hasTrait("B"))
      {
        target_creature->addTrait("B");
      }

      if (!target_creature->hasTrait("L"))
      {
        target_creature->addTrait("L");
      }

      int new_health = static_cast<int>(ceil(target_creature->getHealth() / 2.0));
      target_creature->setHealth(new_health);

      game_->printMsg("I_BLOOD");
    }
    player.getHand().popAt(hand_idx);
  }

  else if (type == SpellType::Graveyard)
  {
    if (arguments.size() != 2)
    {
      game_->printMsg("E_INVALID_PARAM_COUNT_SPELL");
      return;
    }

    std::string graveyard_card_id = Utils::stringToUpper(arguments[1]);
    int graveyard_idx = -1;
    for (std::size_t i = 0; i < player.getGraveyard().size(); ++i)
    {
      if (player.getGraveyard().at(i)->getId() == graveyard_card_id)
      {
        graveyard_idx = static_cast<int>(i);
      }
    }
    if (graveyard_idx == -1)
    {
      game_->printMsg("E_NOT_IN_GRAVEYARD");
      return;
    }

    auto graveyard_card_ptr = player.getGraveyard().at(graveyard_idx);
    auto graveyard_card = std::dynamic_pointer_cast<CreatureCard>(graveyard_card_ptr);

    if (hand_card_id == "MEMRY")
    {
      int mana_cost = ceil(graveyard_card->getManaCost() / 2);
      player.setCurrentMana(player.getCurrentMana() - mana_cost);

      int slot_id = board.getFreeSlot(player_id, ZoneType::Field);
      if (slot_id)
      {
        graveyard_card->resetToBase();
        if (!graveyard_card->hasTrait("H"))
        {
          graveyard_card->addTrait("H");
        }

        if (!graveyard_card->hasTrait("T"))
        {
          graveyard_card->addTrait("T");
        }

        graveyard_card->setHealth(graveyard_card->getBaseHealth());

        board.placeCreature(player_id, ZoneType::Field, slot_id, graveyard_card);
        player.getGraveyard().popAt(graveyard_idx);
      }
      game_->printMsg("I_MEMRY");
    }

    else if (hand_card_id == "REVIV")
    {
      graveyard_card->setHealth(graveyard_card->getBaseHealth());
      player.getHand().addCard(player.getGraveyard().popAt(graveyard_idx));
      game_->printMsg("I_REVIV");
    }
    player.getHand().popAt(hand_idx);
  }
  player.disableCanRedraw();
}
