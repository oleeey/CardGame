#include "TraitsConfig.hpp"

void TraitsConfig::setConfig(std::vector<std::string> new_config)
{
  config_ = new_config;
  initConfig();
}

void TraitsConfig::initConfig()
{
  for (auto line : config_)
  {
    std::vector<std::string> sep_string = Utils::separateString(line, ';');
    traits_.insert({sep_string[1], sep_string[2]});
  }
}
