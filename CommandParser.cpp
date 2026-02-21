#include "CommandParser.hpp"
#include <vector>
#include <iostream>
#include "Utils.hpp"
#include "Game.hpp"

// From KU LiveCoding
// begin
void CommandParser::registerCommand(std::string name, std::shared_ptr<Command> command)
{
  commands_.emplace(std::move(name), std::move(command));
}

void CommandParser::execute(std::string input)
{
  std::string command_name = input;
  std::vector<std::string> arguments = Utils::splitLine(input, " ");
  for (auto &argument : arguments)
  {
    argument = Utils::stringToLower(argument);
  }

  command_name = arguments.at(0);
  arguments.erase(arguments.begin());
  if (commands_.contains(command_name))
  {
    auto command = commands_.at(command_name);
    command->execute(arguments);
  }
  else
  {
    game_->printMsg("E_UNKNOWN_COMMAND");
  }
}
// end
