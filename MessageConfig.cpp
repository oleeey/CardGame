#include "MessageConfig.hpp"

void MessageConfig::setConfig(std::vector<std::string> new_config, const std::string &)
{
  config_ = new_config;
  if (config_.empty() || config_[0] != "MESSAGE")
  {
    is_valid_ = false;
    return;
  }
  initMsgConfig();
}

void MessageConfig::initMsgConfig()
{
  // begin at 1 because magic word is at 0
  for (int index = 1; index < (int)config_.size(); index++)
  {
    std::vector<std::string> separated_string = Utils::separateString(config_[index], ':');
    messages_.insert({separated_string[0], separated_string[1]});
  }
}
