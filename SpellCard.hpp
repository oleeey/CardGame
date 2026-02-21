//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - SpellCard.hpp
//
// Defines the SpellCard class, representing spell cards in the game.
// Stores the spell effect, type, and provides methods for cloning and formatted display.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef SPELL_CARD_HPP
#define SPELL_CARD_HPP

#include "Card.hpp"

enum class SpellType
{
  General,
  Target,
  Graveyard
};

class SpellCard : public Card
{
private:
  std::string effect_;
  SpellType spell_type_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Constructs a new SpellCard object with the specified parameters.
  ///
  /// @param id The unique identifier of the spell card.
  /// @param name The name of the spell card.
  /// @param mana_cost_str The mana cost as a string.
  /// @param effect The effect description of the spell.
  /// @param spell_type The type of the spell as a string (e.g., "SPELLS_GENERAL").
  //
  SpellCard(std::string id, std::string name, std::string mana_cost_str, std::string effect, std::string spell_type)
      : Card(id, name, mana_cost_str, CardType::Spell), effect_(effect)
  {
    if (spell_type == "SPELLS_GENERAL")
    {
      spell_type_ = SpellType::General;
    }
    else if (spell_type == "SPELLS_TARGET")
    {
      spell_type_ = SpellType::Target;
    }
    else if (spell_type == "SPELLS_GRAVEYARD")
    {
      spell_type_ = SpellType::Graveyard;
    }
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default denstructor as we do not need to free dynamic memory.
  //
  ~SpellCard() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the effect description of the spell card.
  ///
  /// @return The spell's effect as a string.
  //
  std::string getEffect()
  {
    return effect_;
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the type of the card.
  ///
  /// @return The card type (Spell).
  //
  CardType getType() override
  {
    return CardType::Spell;
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Creates and returns a copy of the spell card.
  ///
  /// @return A shared pointer to the cloned spell card.
  //
  std::shared_ptr<Card> clone() const override
  {
    return std::make_shared<SpellCard>(*this);
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the type of the card as a string.
  ///
  /// @return The string "Spell".
  //
  std::string getTypeStr() override
  {
    return "Spell";
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns the formatted string lines representing the spell card's visual representation.
  ///
  /// @return A vector of strings containing the formatted spell card lines.
  //
  std::vector<std::string> getCardLines() const override;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the spell type as a string.
  ///
  /// @return The spell type as a string ("General", "Target", "Graveyard", or "Unknown").
  //
  std::string getSpellTypeStr();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the spell type
  ///
  /// @return The spell type
  //
  SpellType getSpellType() { return spell_type_; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks if the spell card's effect matches the specified trait.
  ///
  /// @param trait The trait to check for.
  ///
  /// @return True if the trait matches the effect, false otherwise.
  //
  bool hasTrait(const std::string &trait) const override
  {
    return trait == effect_;
  }
};

#endif // SPELLCARD_HPP
