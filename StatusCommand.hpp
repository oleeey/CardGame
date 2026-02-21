//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - StatusCommand.hpp
//
// Defines the StatusCommand class, which displays the current status of both players.
// Shows role, health, mana, deck size, and graveyard size for each player.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef STATUS_COMMAND_HPP
#define STATUS_COMMAND_HPP

#include "Command.hpp"
class Game;

class StatusCommand : public Command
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
  explicit StatusCommand(Game *game) : game_{game} {};

  //---------------------------------------------------------------------------------------------------------------------
  /// Executes the status command
  ///
  /// @param &arguments const reference to a vector of strings containing the command arguments
  //
  void execute(const std::vector<std::string> &arguments) override;
};

#endif
