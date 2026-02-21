//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - BattleCommand.hpp
//
// Defines the BattleCommand class, which executes combat between creatures
// on the battlefield during the battle phase of the game.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//

#ifndef BATTLE_COMMAND_HPP
#define BATTLE_COMMAND_HPP

#include "Game.hpp"
#include <regex>

class Game;

class BattleCommand : public Command
{
private:
  Game *game_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  /// Constructor
  /// Explicit to prevent implicit conversions.
  ///
  /// @param Game* game Pointer to the game object
  //
  explicit BattleCommand(Game *game) : game_{game} {};

  //---------------------------------------------------------------------------------------------------------------------
  /// Execute the battle command
  ///
  /// @param &arguments const reference to a vector of strings containing the command arguments
  ///
  void execute(const std::vector<std::string> &arguments) override;
};

#endif
