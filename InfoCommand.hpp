//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - InfoCommand.hpp
//
// Defines the InfoCommand class, which displays detailed information about a specified card.
// Shows name, mana cost, type, and specific attributes depending on card type.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef INFO_COMMAND_HPP
#define INFO_COMMAND_HPP

#include "Game.hpp"

class Game;

class InfoCommand : public Command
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
  explicit InfoCommand(Game *game) : game_{game} {};

  //---------------------------------------------------------------------------------------------------------------------
  /// Executes the help command
  ///
  /// @param &arguments const reference to a vector of strings containing the command arguments
  //
  void execute(const std::vector<std::string> &arguments) override;
};

#endif
