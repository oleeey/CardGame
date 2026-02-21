//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - CardsConfig.hpp
//
// Defines the CardsConfig class, which parses card config data.
// Creates corresponding CreatureCard or SpellCard objects and maps them to their id.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef CARDS_CONFIG_HPP
#define CARDS_CONFIG_HPP

#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include "Card.hpp"
#include "CreatureCard.hpp"
#include "SpellCard.hpp"
#include "Utils.hpp"
#include <memory>

class CardsConfig
{
private:
  std::vector<std::string> config_;
  std::map<std::string, std::shared_ptr<Card>> cards_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs CardConfig
  //
  CardsConfig() {}

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default destructor
  //
  ~CardsConfig() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Retrieves and clones the card associated with the specified ID.
  ///
  /// @param id The unique identifier of the card.
  ///
  /// @return A shared pointer to a cloned card.
  ///
  /// @throws std::runtime_error if the card ID is not found.
  //
  std::shared_ptr<Card> getCard(const std::string &id) const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Sets the cards configuration from the provided configuration vector.
  ///
  /// @param new_config The new configuration vector.
  //
  void setConfig(std::vector<std::string> new_config);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Differentiates between creature and spell cards and creates them accordingly.
  /// Logs errors if any line is invalid during parsing.
  //
  void initCardsConfig();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks if a card with the specified ID exists in the configuration.
  ///
  /// @param id The card ID to check.
  ///
  /// @return True if the card exists, false otherwise.
  //
  bool exists(const std::string &id) const;
};

#endif // CARDSCONFIG_HPP
