//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - BoardCommand.hpp
//
// Defines the BoardCommand class, which handles the 'board' command.
// This command toggles whether the game board is displayed after each round,
// and prints it if toggled on.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef BOARD_COMMAND_HPP
#define BOARD_COMMAND_HPP

#include "Game.hpp"

class Game;

//---------------------------------------------------------------------------------------------------------------------
///
/// The BoardCommand class handles the 'board' command input.
/// It toggles the board print setting and optionally displays the current board state.
///
class BoardCommand : public Command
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
  explicit BoardCommand(Game *game) : game_{game} {};
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Executes the board command. Toggles board visibility and prints it if enabled.
  ///
  /// @param arguments A vector of input arguments (should be empty)
  //
  void execute(const std::vector<std::string> &arguments) override;
};

#endif
