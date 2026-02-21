//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - DoneCommand.hpp
//
// Defines the DoneCommand class.
// Handles regeneration and poison effects to all creatures, moves dead creatures to the graveyard,
// and prints the board if enabled.
//
// Defines the DoneCommand class.
// Handles regeneration and poison effects to all creatures, moves dead creatures to the graveyard,
// and prints the board if enabled.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef DONE_COMMAND_HPP
#define DONE_COMMAND_HPP

#include "Command.hpp"
class Game;

class DoneCommand : public Command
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
  explicit DoneCommand(Game *game) : game_{game} {};

  //---------------------------------------------------------------------------------------------------------------------
  /// Executes the done command
  ///
  /// @param &arguments const reference to a vector of strings containing the command arguments
  //
  void execute(const std::vector<std::string> &arguments) override;
};

#endif
