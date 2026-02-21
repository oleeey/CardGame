//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - Creature Card
//
// Defines the CreatureCard class, representing creature cards in the game.
// Stores attack, health, and traits, provides trait manipulation, cloning,
// and formatted string output for displaying the card.
//
// Defines the CreatureCard class, representing creature cards in the game.
// Stores attack, health, and traits, provides trait manipulation, cloning,
// and formatted string output for displaying the card.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef CREATURE_CARD_HPP
#define CREATURE_CARD_HPP

#include "Card.hpp"

class CreatureCard : public Card
{
private:
  int attack_;
  int curr_attack_;
  int health_;
  int curr_health_;
  std::vector<std::string> traits_;
  std::vector<std::string> current_traits_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs a CreatureCard object with the specified ID, name, mana cost, stats, and traits.
  ///
  /// @param id The unique identifier of the creature card.
  /// @param name The name of the creature card.
  /// @param mana_cost_str The mana cost of the creature card as a string.
  /// @param attack The base attack value of the creature.
  /// @param health The base health value of the creature.
  /// @param traits A list of traits assigned to the creature.
  //
  CreatureCard(std::string id, std::string name, std::string mana_cost_str, int attack, int health, std::vector<std::string> traits)
      : Card(id, name, mana_cost_str, CardType::Creature), attack_(attack), curr_attack_(attack),
        health_(health), curr_health_(health), traits_(traits), current_traits_(traits_) {};

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default destructor as we do not need to free dynamic memory.
  //
  ~CreatureCard() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the current attack value of the creature.
  ///
  /// @return The current attack value.
  //
  int getAttack() const override { return curr_attack_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Sets the current attack value of the creature.
  ///
  /// @param new_attack The new attack value to set.

  //
  void setAttack(int new_attack) override { curr_attack_ = new_attack; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the current health value of the creature.
  ///
  /// @return The current health value.
  //
  int getHealth() const override { return curr_health_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the base (original) attack value of the creature.
  ///
  /// @return The base attack value.

  //
  int getBaseAttack() const { return attack_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the base (original) health value of the creature.
  ///
  /// @return The base health value.
  //
  int getBaseHealth() const { return health_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Sets the current health value of the creature.
  ///
  /// @param new_health The new health value to set.
  //
  void setHealth(int new_health) override { curr_health_ = new_health; };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the list of base traits assigned to the creature.
  ///
  /// @return A vector containing the creature's base traits.
  //
  std::vector<std::string> getTraits() { return traits_; };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the type of the card. (Creature)
  ///
  /// @return The type of the card.
  //
  CardType getType() override { return CardType::Creature; };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the type of the card as a string.("Creature")
  ///
  /// @return The type of the card as a string.
  //
  std::string getTypeStr() override { return "Creature"; };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Creates and returns a copy of the card.
  ///
  /// @return A shared pointer to the cloned card.
  //
  std::shared_ptr<Card> clone() const override
  {
    return std::make_shared<CreatureCard>(*this);
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the formatted string lines representing the card.
  ///
  /// @return A vector of strings containing the formatted card lines.
  //
  std::vector<std::string> getCardLines() const override;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks if the creature has the specified trait.
  ///
  /// @param has_trait The trait to check for.
  /// @return True if the creature has the specified trait, false otherwise
  //
  bool hasTrait(const std::string &trait) const override;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Adds a new trait to the creature if it does not already have it.
  ///
  /// @param trait The trait to add.
  //
  void addTrait(const std::string &trait) override;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Resets the creature's current stats and traits to their base values.
  //
  void resetToBase();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns a formatted string representing the creature's traits line.
  ///
  /// @return The formatted traits line as a string.
  //
  std::string getTraitsLine() const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns a formatted string listing all base traits of the creature. (For info command)
  ///
  /// @return The base traits as a comma-separated string.
  //
  std::string getTraitsLineInfo() const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Removes the specified trait from the creature if it exists.
  ///
  /// @param trait_to_remove The trait to remove.
  /// @return True if the trait was removed, false otherwise.
  //
  bool removeTrait(const std::string &trait_to_remove);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the creature's current traits.
  ///
  /// @return A vector containing the current traits.
  //
  std::vector<std::string> getCurrentTraits() const { return current_traits_; };
};

#endif // CREATURECARD_HPP
