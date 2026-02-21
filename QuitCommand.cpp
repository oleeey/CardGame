#include "QuitCommand.hpp"
#include "Game.hpp"

void QuitCommand::execute(const std::vector<std::string> &arguments)
{
  if (arguments.size() != 0)
  {
    game_->printMsg("E_INVALID_PARAM_COUNT");
    return;
  }

  game_->gameOver();
  game_->quit();
}
