//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - GameConfig.hpp
//
// Defines the GameConfig class, which parses and stores game configuration data.
// Provides access to player health, rounds, deck size, mana pool, and deck lists.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef GAME_CONFIG_HPP
#define GAME_CONFIG_HPP

#include <iostream>
#include <vector>
#include <map>

class GameConfig
{
private:
  std::vector<std::string> config_;
  std::string deck1_;
  std::string deck2_;
  int player_health_;
  int max_rounds_;
  int deck_size_;
  int mana_pool_size_;
  bool is_valid_ = true;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs a new GameConfig object.
  //
  GameConfig() {};

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Default destructor as we do not need to free dynamic memory.
  //
  ~GameConfig() = default;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns the default player health value.
  ///
  /// @return The default player health.
  //
  int getPlayerHealth()
  {
    return player_health_;
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns the maximal rounds to play
  ///
  /// @return The maximal rounds to play
  //
  int getMaxRounds()
  {
    return max_rounds_;
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns the size of the deck
  ///
  /// @return The size of the deck
  //
  int getDeckSize()
  {
    return deck_size_;
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the size of the mana pool.
  ///
  /// @return The size of the mana pool.
  //
  //
  int getManaPool()
  {
    return mana_pool_size_;
  };

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Returns the deck string for the specified deck number.
  ///
  /// @param num The deck number (1 or 2).
  /// @return The deck string, or an empty string if the number is invalid.
  //
  std::string getDeckString(int num);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Sets the game configuration from the provided configuration vector.
  ///
  /// @param new_config The new configuration vector.
  //
  void setConfig(std::vector<std::string> new_config, const std::string &config_path);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Initializes the game configuration parameters from the loaded config data.
  ///
  //
  void initGameConfig();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  ///
  /// Prints the current game configuration parameters.
  //
  void printGameConfig();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks if game config is correct. (opens and also start with the magic number)
  ///
  /// @return if game config is correct
  //
  bool isValid() { return is_valid_; };
};

#endif // GAMECONFIG_HPP
