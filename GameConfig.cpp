#include "GameConfig.hpp"

std::string GameConfig::getDeckString(int num)
{
  switch (num)
  {
  case 1:
    return deck1_;
  case 2:
    return deck2_;
  default:
    return "";
  }
}

void GameConfig::setConfig(std::vector<std::string> new_config, const std::string &)
{
  config_ = new_config;
  if (config_.empty() || config_[0] != "GAME")
  {
    is_valid_ = false;
    return;
  }
  initGameConfig();
}

void GameConfig::initGameConfig()
{
  player_health_ = std::stoi(config_[1]);
  max_rounds_ = std::stoi(config_[2]);
  deck_size_ = std::stoi(config_[3]);
  mana_pool_size_ = std::stoi(config_[4]);
  deck1_ = config_[6];
  deck2_ = config_[7];
}

void GameConfig::printGameConfig()
{
  std::cout << "Player Health: " << player_health_ << "\nMax Rounds: " << max_rounds_
            << "\nDeck Size: " << deck_size_ << "\nMana Pool Size: " << mana_pool_size_ << "\n";
}
