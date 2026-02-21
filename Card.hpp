//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - Card.hpp
//
// Defines the abstract Card base class for all cards used in the game.
// Cards can be either creatures or spells and provide common attributes
// such as name, mana cost, and card ID.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef CARD_HPP
#define CARD_HPP

#include <memory>
#include "Utils.hpp"

//---------------------------------------------------------------------------------------------------------------------
///
/// Enumeration of card types: Creature or Spell.
//
enum class CardType
{
  Creature,
  Spell
};

//---------------------------------------------------------------------------------------------------------------------
///
/// The Card class is an abstract base class for all cards in the game.
/// It provides common fields like ID, name, mana cost, and defines
/// a virtual interface for card-specific behavior (e.g., traits, stats).
///
class Card
{
protected:
  std::string id_;
  std::string name_;
  CardType type_;
  int mana_cost_;
  int first_played_in_round_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs a Card with basic properties.
  ///
  /// @param id Unique ID of the card
  /// @param name Name of the card
  /// @param mana_cost_str Mana cost as string ("x" is treated as -1)
  /// @param type Card type (Creature or Spell)
  //
  Card(std::string id, std::string name, std::string mana_cost_str, CardType type)
      : id_(id), name_(name), type_(type), first_played_in_round_(-1)
  {
    if (Utils::stringToLower(mana_cost_str) == "x")
    {
      mana_cost_ = -1;
    }
    else
    {
      mana_cost_ = std::stoi(mana_cost_str);
    }
  }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Virtual destructor.
  //
  virtual ~Card() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the card ID.
  ///
  /// @return Card ID
  //
  std::string getId();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the card name.
  ///
  /// @return Name of the card
  //
  const std::string getName() const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the mana cost.
  ///
  /// @return Mana cost (or -1 if 'X')
  //
  int getManaCost();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gets the base attack value (default: 0 for non-creatures).
  //
  virtual int getAttack() const { return 0; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Sets the attack value. Default does nothing.
  //
  virtual void setAttack(int) {}

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gets the base health value (default: 0 for non-creatures).
  //
  virtual int getHealth() const { return 0; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Sets the health value. Default does nothing.
  //
  virtual void setHealth([[maybe_unused]] int new_health) {}

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the card type.
  //
  virtual CardType getType() = 0;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the card type as a string.
  //
  virtual std::string getTypeStr() = 0;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Clones the card object.
  ///
  /// @return A new shared_ptr clone of this card
  //
  virtual std::shared_ptr<Card> clone() const = 0;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns a list of display lines for visual representation.
  //
  virtual std::vector<std::string> getCardLines() const = 0;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks if the card has a specific trait.
  ///
  /// @param trait Trait identifier (e.g. 'L', 'B', etc.)
  ///
  /// @return true if trait is present
  //
  virtual bool hasTrait(const std::string &trait) const = 0;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Adds a trait to the card (optional override).
  ///
  /// @param trait Trait identifier
  //
  virtual void addTrait([[maybe_unused]] const std::string &trait) {}

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the round in which the card was first played.
  //
  int getCardsFirstRound() { return first_played_in_round_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Sets the round number when the card was first played.
  ///
  /// @param round The round number
  //
  void setCardsFirstRound(int round) { first_played_in_round_ = round; }
};

#endif // CARD_HPP
