//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - Board.hpp
//
// Defines the Board class, which manages both players' field and battle zones.
// It provides methods to move, challenge, damage, and print cards on the board,
// and resolve mechanics like traits and temporary or undying creatures.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef BOARD_HPP
#define BOARD_HPP

#include "PlayerZone.hpp"
#include "PlayerId.hpp"
#include "ZoneType.hpp"
#include "Player.hpp"
#include "Card.hpp"
#include "Slot.hpp"

#include <string>

class Game;

class Board
{
  PlayerZone player1_zone_;
  PlayerZone player2_zone_;
  bool board_active_;
  Game &game_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs the Board and initializes zone state.
  ///
  /// @param game Reference to the current Game instance
  //
  explicit Board(Game &game);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// We do not allow assigning one Board object to another one.
  //
  Board(Board &) = delete;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default destructor as we do not need to free dynamic memory.
  //
  ~Board() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Places a creature card into the specified zone and slot for a player.
  ///
  /// @param player The ID of the player (PlayerId::One or PlayerId::Two).
  /// @param zone The target zone (Field or Battle).
  /// @param slot_id The ID of the target slot (1-7).
  /// @param card The creature card to place.
  ///
  /// @return true if the placement was successful
  //
  bool placeCreature(PlayerId player, ZoneType zone, int slot_id, std::shared_ptr<Card> card);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Removes a creature from the specified zone and slot.
  ///
  /// @param player The ID of the player (PlayerId::One or PlayerId::Two).
  /// @param zone The zone to remove the creature from (Field or Battle).
  /// @param slot_id The ID of the slot (1-7).
  ///
  /// @return true if the removal was successful
  //
  bool removeCreature(PlayerId player, ZoneType zone, int slot_id);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Prints the current board state for both players.
  /// @param defender Reference to the defending player.
  /// @param attacker Reference to the attacking player.
  //
  void printBoard(Player &defender, Player &attacker);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns a reference to the specified slot for a given player and zone.
  ///
  /// @param p The player whose zone is accessed.
  /// @param zone The zone (Field or Battle) to access.
  /// @param slot_id The ID of the slot (1-7).
  ///
  /// @return a reference to a slot based on player, zone and slot ID.
  //
  Slot &slot(const Player &p, ZoneType zone, int slot_id);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks if a slot is occupied in the battle zone.
  ///
  /// @param pid The player ID (1 or 2).
  /// @param slot_id The ID of the battle slot (1-7).
  ///
  /// @return true if the slot is occupied; false otherwise.
  //
  bool occupiedInBattle(int pid, int slot_id);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks if a specific slot has a creature.
  ///
  /// @param pl_id The player ID (1 or 2).
  /// @param slot_id The ID of the slot (1-7).
  /// @param zone The zone (Field or Battle) to check.
  ///
  /// @return true if the slot has a creature; false otherwise.
  //
  bool hasCreature(int pid, int slot_id, ZoneType zone);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks whether a given field slot belongs to the player.
  ///
  /// @param pl_id The player ID (1 or 2).
  /// @param slot The ID of the field slot (1-7).
  ///
  /// @return true if the field slot exists for the player; false otherwise.
  //
  bool isOwnFieldSlot(int pl_id, int slot);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks if a card entered a slot on the same round.
  ///
  /// @param pl_id The player ID (1 or 2).
  /// @param slot_index The ID of the slot (1-7).
  /// @param zone The zone (Field or Battle) to check.
  /// @param curr_round The current round number.
  ///
  /// @return true if the creature entered in the current round; false otherwise.
  //
  bool enteredOnSameRound(int p_id, int slot_index_field, ZoneType zone, int curr_round);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks if a creature in the given slot has a specific trait.
  ///
  /// @param pl_id The player ID (1 or 2).
  /// @param slot_index The ID of the slot (1-7).
  /// @param zone The zone (Field or Battle) to check.
  /// @param trait The trait identifier to check for (e.g., "H", "B", "T").
  ///
  /// @return true if the creature has the specified trait; false otherwise.
  //
  bool creatureHasTrait(int p_id, int slot_index, ZoneType zone, std::string trait);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Moves a creature from the field zone to the battle zone.
  ///
  /// @param pl_id The player ID (1 or 2).
  /// @param slot_index_field The ID of the field slot (1-7) to move the creature from.
  /// @param slot_index_battle The ID of the battle slot (1-7) to place the creature into.
  //
  void moveCreatureToBattle(int pl_id, int slot_index_field, int slot_index_battle);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Moves surviving battle creatures back to the field, others to the graveyard.
  ///
  /// @param player Reference to the player whose creatures are moved.
  //
  void moveCreatureBackToField(Player &player);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Removes temporary creatures (with 'T') from the field or battle zone.
  ///
  /// @param player Reference to the player whose creatures are processed.
  //
  void moveTemporaryCreaturesToGraveyard(Player &player);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Resolves the undying trait for creatures in the graveyard.
  ///
  /// @param player Reference to the player whose graveyard is processed.
  //
  void resolveUndyingReentry(Player &player);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Access player zone based on player ID (non-const).
  ///
  /// @param id The player ID (1 or 2).
  ///
  /// @return Reference to the corresponding PlayerZone.
  //
  PlayerZone &playerZone(int id);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Access player zone based on player ID (const).
  ///
  /// @param id The player ID (1 or 2).
  ///
  /// @return Constant reference to the corresponding PlayerZone.
  //
  const PlayerZone &playerZone(int id) const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Adds given traits to all cards in the specified zone.
  ///
  /// @param zone A vector of slots representing a zone (Field or Battle).
  /// @param traits A list of traits to add to each creature in the occupied slots.
  //
  void addTraitsToZone(std::vector<Slot> zone, std::vector<std::string> traits);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Adds traits to all of a player's creatures in field and battle zones.
  ///
  /// @param id The PlayerId (One or Two) of the player whose creatures are updated.
  /// @param traits A list of traits to add to each creature.
  //
  void addTraitsToAllPlayerCreatures(PlayerId id, std::vector<std::string> traits);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Increases attack value of all creatures in a given zone.
  ///
  /// @param zone A vector of slots representing a zone (Field or Battle).
  /// @param increase_by The amount by which to increase each creature's attack.
  //
  void increaseAttackInZone(std::vector<Slot> zone, int increase_by);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Increases attack of all player creatures in both zones.
  ///
  /// @param id The PlayerId (One or Two) of the player whose creatures are updated.
  /// @param increase_by The amount by which to increase each creature's attack.
  //
  void increaseAllPlayerCreaturesAttack(PlayerId id, int increase_by);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Applies damage to all cards in a zone, sends dead ones to graveyard.
  ///
  /// @param player Reference to the player whose zone is affected.
  /// @param zone A vector of slots representing the zone (Field or Battle).
  /// @param type The zone type (Field or Battle).
  /// @param damage The amount of damage to apply to each creature.
  //
  void damageAllInZone(Player &player, std::vector<Slot> zone, ZoneType type, int damage);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Damages all creatures controlled by a player in all zones.
  ///
  /// @param id The PlayerId (One or Two) of the player whose creatures are damaged.
  /// @param damage The amount of damage to apply to each creature.
  //
  void damageAllPlayerCreatures(PlayerId id, int damage);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Resolves the challenge effect if the card has the trait.
  ///
  /// @param card The creature card being placed that may trigger the challenge.
  /// @param opp_id The opponent's player ID (1 or 2).
  /// @param slot_id The slot ID (1-7) where the challenge may occur.
  //
  void challenge(std::shared_ptr<Card> card, int opp_id, int slot_id);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gets a specific card from a slot (used for targeting effects).
  ///
  /// @param player Reference to the current player issuing the command.
  /// @param is_opponent_side_field True if targeting the opponent's zones; false for own zones.
  /// @param target_zone_type The zone type (Field or Battle) to access.
  /// @param slot_index_field The ID of the slot (1-7) in the target zone.
  ///
  /// @return Shared pointer to the card in the specified slot, or nullptr if empty.
  //
  std::shared_ptr<Card> getTargetCard(Player &player, bool is_opponent_side_field,
                                      ZoneType target_zone_type, int slot_index_field);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the index of the first free slot in the specified zone.
  ///
  /// @param id The PlayerId (One or Two) of the player to check.
  /// @param zone_type The zone type (Field or Battle) to search.
  ///
  /// @return Slot index (1-7), or 0 if full
  //
  int getFreeSlot(PlayerId id, ZoneType zone_type);
};

#endif // BOARD_HPP
