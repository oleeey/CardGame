//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - Slot.hpp
//
// Defines the Slot class, which represents a single slot on the field or battle zone.
// Manages placing, removing, and accessing a creature card, and provides string output for display.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef SLOT_HPP
#define SLOT_HPP

#include "Card.hpp"
#include <vector>
#include <string>

class Slot
{
  int id_;
  std::shared_ptr<Card> card_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs a new Slot object.
  //
  Slot(int id);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default copy constructor as we do not need to free dynamic memory.
  //
  Slot(const Slot &) = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default destructor as we do not need to free dynamic memory.
  //
  ~Slot() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Get the slot id
  ///
  /// @return id of the slot
  //
  int getId() const { return id_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// checks if slot is occupied
  ///
  /// @return true if slot is occupied false if not
  //
  bool isOccupied() const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Places creature on the slot
  ///
  ///@param card the card that is placed on the slot
  ///
  /// @return true if placing was succesfull
  //
  bool placeCreature(std::shared_ptr<Card> card);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// removes creature from the slot
  //
  void removeCreature();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// gets and removes the creature from the slot
  ///
  ///@return card that was returned
  //
  std::shared_ptr<Card> getAndRemoveCreature();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// get the strings for printing the slot
  ///
  /// @return vector of strings that will get printed
  //
  std::vector<std::string> getSlotStrings();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the card currently placed in the slot.
  ///
  /// @return A shared pointer to the card in the slot.
  //
  std::shared_ptr<Card> card() noexcept
  {
    return card_;
  }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the card currently placed in the slot.
  ///
  /// @return A shared pointer to the card in the slot.
  //
  const std::shared_ptr<Card> card() const noexcept
  {
    return card_;
  }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks if the card in the slot has the specified trait.
  ///
  /// @param trait The trait to check for.
  /// @return True if the card has the trait, false otherwise.
  //
  bool hasTrait(std::string trait) { return card_->hasTrait(trait); }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the round number when the card entered the game.
  ///
  /// @return The round the card was first played.
  //
  int getEnteredRound() { return card_->getCardsFirstRound(); }
};

#endif
