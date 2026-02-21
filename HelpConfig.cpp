#include "HelpConfig.hpp"
#include "Utils.hpp"

HelpConfig::HelpConfig(const std::string &config_path)
{
  command_list_ = Utils::getConfig(config_path);
}

void HelpConfig::printHelp()
{
  for (const auto &line : HelpConfig::command_list_)
  {
    std::cout << line << std::endl;
  }
}