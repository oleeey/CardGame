#include "HelpCommand.hpp"
#include "Game.hpp"

void HelpCommand::execute(const std::vector<std::string> &arguments)
{
  if (!arguments.empty())
  {
    game_->printMsg("E_INVALID_PARAM_COUNT");
    return;
  }
  help_config_.printHelp();
}
