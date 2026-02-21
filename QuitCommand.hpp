//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - QuitCommand.hpp
//
// Defines the QuitCommand class, which ends the game immediately when executed.
// Sets the game state to game over and quit.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef QUIT_COMMAND_HPP
#define QUIT_COMMAND_HPP

#include "Command.hpp"
class Game;

class QuitCommand : public Command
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
  explicit QuitCommand(Game *game) : game_{game} {};

  //---------------------------------------------------------------------------------------------------------------------
  /// Executes the quit command
  ///
  /// @param &arguments const reference to a vector of strings containing the command arguments
  //
  void execute(const std::vector<std::string> &arguments) override;
};

#endif
