//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - PlayerZone.hpp
//
// Defines the PlayerZone class, which manages a player's battle and field zones.
// Provides methods to place, remove, access, and display creatures in both zones.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef PLAYER_ZONE_HPP
#define PLAYER_ZONE_HPP

#include "Slot.hpp"
#include "Card.hpp"
#include "ZoneType.hpp"

#include <vector>
#include <string>

class PlayerZone
{
  std::vector<Slot> field_zone_;
  std::vector<Slot> battle_zone_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs a new PlayerZone object.
  //
  PlayerZone();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Deleted copy constructor to prevent copying of PlayerZone objects.
  //
  PlayerZone(PlayerZone &) = delete;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default destructor as we do not need to free dynamic memory.
  //
  ~PlayerZone() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns a pointer to the slot with the specified ID in the given zone.
  ///
  /// @param zone The zone to search (Battle or Field).
  /// @param slot_id The ID of the slot to find.
  ///
  /// @return Pointer to the slot if found, nullptr otherwise.
  //
  Slot *getSlot(ZoneType zone, int slot_id);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns a pointer to the slot with the specified ID in the given zone.
  ///
  /// @param zone The zone to search (Battle or Field).
  /// @param slot_id The ID of the slot to find.
  /// @return Pointer to the slot if found, nullptr otherwise.
  //
  const Slot *getSlot(ZoneType zone, int slot_id) const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Attempts to place a creature card into the specified slot within the given zone.
  ///
  /// @param zone The zone where the creature should be placed (Battle or Field).
  /// @param slot_id The ID of the slot where the creature will be placed.
  /// @param card The creature card to place.
  ///
  /// @return True if the creature was successfully placed, false otherwise.
  //
  bool placeCreature(ZoneType zone, int slot_id, std::shared_ptr<Card> card);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Removes a creature from the specified slot in the given zone.
  ///
  /// @param zone The zone to remove the creature from (Battle or Field).
  /// @param slot_id The ID of the slot to clear.
  ///
  /// @return True if a creature was removed, false otherwise.
  //
  bool removeCreature(ZoneType zone, int slot_id);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Retrieves and removes the creature from the specified slot in the given zone.
  ///
  /// @param zone The zone to search (Battle or Field).
  /// @param slot_index The ID of the slot.
  ///
  /// @return A shared pointer to the removed creature, or nullptr if none found.
  //
  std::shared_ptr<Card> getAndRemoveCreature(ZoneType field, int slot_index_field);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks if the specified slot in the given zone is occupied.
  ///
  /// @param zone The zone to check (Battle or Field).
  /// @param slot_id The ID of the slot to check.
  ///
  /// @return True if the slot is occupied, false otherwise.
  //
  bool isOccupied(ZoneType zone, int slot_id);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns a vector of formatted strings representing the specified player zone.
  ///
  /// @param zone The zone to represent (Battle or Field).
  ///
  /// @return A vector of strings, each representing a line of the zone's display.
  //
  std::vector<std::string> getPlayerZoneString(ZoneType zone);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks if the field zone contains a slot with the specified ID.
  ///
  /// @param id The slot ID to check for.
  /// @return True if the field zone contains the slot, false otherwise.
  //
  bool hasFieldSlot(int id);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns a copy of the field zone slots.
  ///
  /// @return A vector containing the field zone slots.
  //
  const std::vector<Slot> getFieldZone()
  {
    return field_zone_;
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns a copy of the battle zone slots.
  ///
  /// @return A vector containing the battle zone slots.
  //
  const std::vector<Slot> getBattleZone()
  {
    return battle_zone_;
  };
};

#endif
