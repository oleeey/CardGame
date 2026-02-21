//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - CommandParser.hpp
//
// Defines the ConfigParser class, which maps command names to Command objects.
// Extracts command name and arguments from user input and executes the corresponding command
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef COMMAND_PARSER_HPP
#define COMMAND_PARSER_HPP

#include <string>
#include <map>
#include <memory>
#include "Command.hpp"

class Game;
// From KU LiveCoding
// begin
class CommandParser
{
private:
  Game *game_;
  std::map<std::string, std::shared_ptr<Command>> commands_;

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs a CommandParser object and assigns the game pointer.
  /// Explicit to prevent implicit conversions.
  ///
  /// @param game Pointer to the Game object that the parser interacts with.
  //
  explicit CommandParser(Game *game) : game_(game) {}

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Registers a new command by associating a command name with its corresponding Command object.
  ///
  /// @param name The name of the command (lowercase string).
  /// @param command Shared pointer to the Command object implementing the command.
  //
  void registerCommand(std::string name, std::shared_ptr<Command> command);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Parses the user input, extracts the command name and arguments,
  // and executes the corresponding command.
  ///
  /// @param input The full user input string to be parsed and executed.
  //
  void execute(std::string input);
};
// end

#endif
