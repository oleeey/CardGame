#include "Board.hpp"
#include "Game.hpp"

Board::Board(Game &game) : player1_zone_{}, player2_zone_{}, board_active_{true}, game_{game} {}

bool Board::placeCreature(PlayerId player, ZoneType zone, int slot_id, std::shared_ptr<Card> card)
{
  switch (player)
  {
  case PlayerId::One:
    return player1_zone_.placeCreature(zone, slot_id, card);
    break;

  case PlayerId::Two:
    return player2_zone_.placeCreature(zone, slot_id, card);
    break;

  default:
    return false;
    break;
  }
  return false;
}

bool Board::removeCreature(PlayerId player, ZoneType zone, int slot_id)
{
  switch (player)
  {
  case PlayerId::One:
    return player1_zone_.removeCreature(zone, slot_id);
    break;

  case PlayerId::Two:
    return player2_zone_.removeCreature(zone, slot_id);
    break;

  default:
    return false;
    break;
  }

  return false;
}

void Board::printBoard(Player &defender, Player &attacker)
{
  if (!board_active_)
  {
    return;
  }

  std::vector<std::string> defender_field;
  std::vector<std::string> defender_battle;
  std::vector<std::string> attacker_field;
  std::vector<std::string> attacker_battle;

  if (defender.getID() == 1 && attacker.getID() == 2)
  {
    defender_field = player1_zone_.getPlayerZoneString(ZoneType::Field);
    defender_battle = player1_zone_.getPlayerZoneString(ZoneType::Battle);
    attacker_field = player2_zone_.getPlayerZoneString(ZoneType::Field);
    attacker_battle = player2_zone_.getPlayerZoneString(ZoneType::Battle);
  }
  else if (defender.getID() == 2 && attacker.getID() == 1)
  {
    defender_field = player2_zone_.getPlayerZoneString(ZoneType::Field);
    defender_battle = player2_zone_.getPlayerZoneString(ZoneType::Battle);
    attacker_field = player1_zone_.getPlayerZoneString(ZoneType::Field);
    attacker_battle = player1_zone_.getPlayerZoneString(ZoneType::Battle);
  }
  else
  {
    std::cout << "[ERROR] THERE ARE ONLY ID 1 AND 2 " << std::endl;
    return;
  }

  std::cout << "================================== DEFENDER: PLAYER " << defender.getID()
            << " ===================================\n";

  for (const auto &line : defender_field)
  {

    std::cout << line << std::endl;
  }

  game_.printMsg("D_BORDER_A");

  for (const auto &line : defender_battle)
  {

    std::cout << line << std::endl;
  }

  game_.printMsg("D_BORDER_B");

  for (const auto &line : attacker_battle)
  {
    std::cout << line << std::endl;
  }

  game_.printMsg("D_BORDER_A");

  for (const auto &line : attacker_field)
  {
    std::cout << line << std::endl;
  }

  std::cout << "================================== ATTACKER: PLAYER " << attacker.getID()
            << " ===================================\n";
}

Slot &Board::slot(const Player &p, ZoneType zone, int slot_id)
{
  PlayerZone &z = (p.getID() == 1) ? player1_zone_ : player2_zone_;
  Slot *s = z.getSlot(zone, slot_id);
  if (!s)
    throw std::out_of_range("invalid slot id");
  return *s;
}

bool Board::occupiedInBattle(int pid, int slot_id)
{
  return slot(pid, ZoneType::Battle, slot_id).isOccupied();
}

bool Board::hasCreature(int pl_id, int slot_id, ZoneType zone)
{
  return slot(pl_id, zone, slot_id).isOccupied();
}

bool Board::isOwnFieldSlot(int pl_id, int slot)
{
  if (pl_id == 1)
  {
    return player1_zone_.hasFieldSlot(slot);
  }
  else if (pl_id == 2)
  {
    return player2_zone_.hasFieldSlot(slot);
  }
  else
  {
    return false;
  }
}

bool Board::enteredOnSameRound(int pl_id, int slot_index, ZoneType zone, int curr_round)
{
  return slot(pl_id, zone, slot_index).getEnteredRound() == curr_round;
}

bool Board::creatureHasTrait(int pl_id, int slot_index, ZoneType zone, std::string trait)
{
  return slot(pl_id, zone, slot_index).hasTrait(trait);
}

void Board::moveCreatureToBattle(int pl_id, int slot_index_field, int slot_index_battle)
{
  std::shared_ptr<Card> card;

  switch (pl_id)
  {
  case 1:
    card = player1_zone_.getAndRemoveCreature(ZoneType::Field, slot_index_field);
    challenge(card, 2, slot_index_battle);
    player1_zone_.placeCreature(ZoneType::Battle, slot_index_battle, card);
    return;

  case 2:
    card = player2_zone_.getAndRemoveCreature(ZoneType::Field, slot_index_field);
    challenge(card, 1, slot_index_battle);
    player2_zone_.placeCreature(ZoneType::Battle, slot_index_battle, card);
    return;

  default:
    return;
  }
}

void Board::moveCreatureBackToField(Player &player)
{
  PlayerZone &player_zone = (player.getID() == 1) ? player1_zone_ : player2_zone_;
  std::vector<int> free_field_slots;

  for (int field_slot = 1; field_slot <= 7; ++field_slot)
  {
    if (!hasCreature(player.getID(), field_slot, ZoneType::Field))
    {
      free_field_slots.push_back(field_slot);
    }
  }

  std::vector<std::shared_ptr<CreatureCard>> survivors;

  for (int battle_slot = 1; battle_slot <= 7; ++battle_slot)
  {
    if (!hasCreature(player.getID(), battle_slot, ZoneType::Battle))
    {
      continue;
    }

    auto base_ptr = player_zone.getAndRemoveCreature(ZoneType::Battle, battle_slot);
    auto creature = std::static_pointer_cast<CreatureCard>(base_ptr);

    if (creature->getHealth() > 0)
    {
      survivors.push_back(creature);
    }
    else
    {
      player.getGraveyard().addCard(creature);
    }
  }

  for (size_t i = 0; i < survivors.size(); ++i)
  {
    if (i < free_field_slots.size())
    {
      int target_slot = free_field_slots[i];
      player_zone.placeCreature(ZoneType::Field, target_slot, survivors[i]);
    }
    else
    {
      player.getGraveyard().addCard(survivors[i]);
    }
  }
}

void Board::moveTemporaryCreaturesToGraveyard(Player &player)
{
  PlayerZone &zone = (player.getID() == 1) ? player1_zone_ : player2_zone_;

  for (int slot = 1; slot <= 7; ++slot)
  {
    if (!hasCreature(player.getID(), slot, ZoneType::Battle))
    {
      continue;
    }

    auto base_ptr = zone.getAndRemoveCreature(ZoneType::Battle, slot);
    auto creature = std::static_pointer_cast<CreatureCard>(base_ptr);

    if (creature->getHealth() > 0 && creature->hasTrait("T"))
    {
      player.getGraveyard().addCard(creature);
      game_.printMsg("I_TEMPORARY");
    }
    else
    {
      zone.placeCreature(ZoneType::Battle, slot, creature);
    }
  }

  for (int slot = 1; slot <= 7; ++slot)
  {
    if (!hasCreature(player.getID(), slot, ZoneType::Field))
    {
      continue;
    }

    auto base_ptr = zone.getAndRemoveCreature(ZoneType::Field, slot);
    auto creature = std::static_pointer_cast<CreatureCard>(base_ptr);

    if (creature->getHealth() > 0 && creature->hasTrait("T"))
    {
      player.getGraveyard().addCard(creature);
      game_.printMsg("I_TEMPORARY");
    }
    else
    {
      zone.placeCreature(ZoneType::Field, slot, creature);
    }
  }
}

void Board::resolveUndyingReentry(Player &player)
{
  PlayerZone &zone = (player.getID() == 1) ? player1_zone_ : player2_zone_;
  auto &graveyard = player.getGraveyard();
  auto &cards = graveyard.getCards();

  std::vector<std::shared_ptr<CreatureCard>> to_reenter;

  for (int i = int(cards.size()) - 1; i >= 0; --i)
  {
    auto base_card = cards[i];
    auto creature = std::dynamic_pointer_cast<CreatureCard>(base_card);

    if (creature && creature->hasTrait("U"))
    {
      to_reenter.push_back(creature);
    }
  }

  for (auto &creature : to_reenter)
  {
    int free_slot = 0;
    for (int slot = 1; slot <= 7; ++slot)
    {
      if (!hasCreature(player.getID(), slot, ZoneType::Field))
      {
        free_slot = slot;
        break;
      }
    }

    if (free_slot > 0)
    {
      graveyard.removeCard(creature);
      creature->resetToBase();
      zone.placeCreature(ZoneType::Field, free_slot, creature);
      creature->removeTrait("U");
      game_.printMsg("I_UNDYING");
    }
  }
}

PlayerZone &Board::playerZone(int id)
{
  return (id == 1) ? player1_zone_ : player2_zone_;
}

const PlayerZone &Board::playerZone(int id) const
{
  return (id == 2) ? player2_zone_ : player1_zone_;
}

void Board::addTraitsToZone(std::vector<Slot> zone, std::vector<std::string> traits)
{
  for (auto slot : zone)
  {
    if (slot.isOccupied())
    {
      auto card = slot.card();
      for (auto trait : traits)
      {
        card->addTrait(trait);
      }
    }
  }
}

void Board::addTraitsToAllPlayerCreatures(PlayerId id, std::vector<std::string> traits)
{
  PlayerZone zone;
  zone = id == PlayerId::One ? player1_zone_ : player2_zone_;

  addTraitsToZone(zone.getFieldZone(), traits);
  addTraitsToZone(zone.getBattleZone(), traits);
}

void Board::increaseAttackInZone(std::vector<Slot> zone, int increase_by)
{
  for (auto slot : zone)
  {
    if (slot.isOccupied())
    {
      slot.card()->setAttack(slot.card()->getAttack() + increase_by);
    }
  }
}

void Board::increaseAllPlayerCreaturesAttack(PlayerId id, int increase_by)
{
  PlayerZone zone;
  zone = id == PlayerId::One ? player1_zone_ : player2_zone_;

  increaseAttackInZone(zone.getFieldZone(), increase_by);
  increaseAttackInZone(zone.getBattleZone(), increase_by);
}

void Board::damageAllInZone(Player &player, std::vector<Slot> zone, ZoneType type, int damage)
{
  for (auto slot : zone)
  {
    if (slot.isOccupied())
    {
      auto card = slot.card();
      card->setHealth(card->getHealth() - damage);

      if (card->getHealth() <= 0)
      {
        game_.moveToGraveyard(player, slot.getId(), type);
      }
    }
  }
}

void Board::damageAllPlayerCreatures(PlayerId id, int damage)
{
  PlayerZone zone;
  Player *player;
  if (id == PlayerId::One)
  {
    zone = player1_zone_;
    player = &game_.player1();
  }
  else
  {
    zone = player2_zone_;
    player = &game_.player2();
  }

  damageAllInZone(*player, zone.getFieldZone(), ZoneType::Field, damage);
  damageAllInZone(*player, zone.getBattleZone(), ZoneType::Battle, damage);
}

void Board::challenge(std::shared_ptr<Card> card, int opp_id, int slot_id)
{
  if (!card->hasTrait("C"))
  {
    return;
  }

  if (!hasCreature(opp_id, slot_id, ZoneType::Field))
  {
    return;
  }

  if (hasCreature(opp_id, slot_id, ZoneType::Battle))
  {
    return;
  }

  std::shared_ptr<Card> opponent_creature;
  if (opp_id == 1)
  {
    opponent_creature = player1_zone_.getAndRemoveCreature(ZoneType::Field, slot_id);
    player1_zone_.placeCreature(ZoneType::Battle, slot_id, opponent_creature);
  }
  else
  {
    opponent_creature = player2_zone_.getAndRemoveCreature(ZoneType::Field, slot_id);
    player2_zone_.placeCreature(ZoneType::Battle, slot_id, opponent_creature);
  }
  game_.printMsg("I_CHALLENGER");
}

std::shared_ptr<Card> Board::getTargetCard(Player &player, bool is_opponent_side_field, ZoneType target_zone_type,
                                           int slot_index_field)
{

  const PlayerZone &target_zone = (player.getID() == 1 ? (is_opponent_side_field ? player2_zone_ : player1_zone_)
                                                       : (is_opponent_side_field ? player1_zone_ : player2_zone_));

  return target_zone.getSlot(target_zone_type, slot_index_field)->card();
  ;
}

int Board::getFreeSlot(PlayerId id, ZoneType zone_type)
{
  PlayerZone player_zone;
  std::vector<Slot> zone;
  int pid;

  if (id == PlayerId::One)
  {
    player_zone = player1_zone_;
    pid = 1;
  }
  else
  {
    player_zone = player2_zone_;
    pid = 2;
  }
  zone = zone_type == ZoneType::Field ? player_zone.getFieldZone() : player_zone.getBattleZone();

  for (int slot = 1; slot <= 7; ++slot)
  {
    if (!hasCreature(pid, slot, zone_type))
    {
      return slot;
    }
  }
  return 0;
}
