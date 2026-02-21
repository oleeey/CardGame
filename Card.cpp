#include "Card.hpp"

std::string Card::getId()
{
  return id_;
}

const std::string Card::getName() const
{
  return name_;
}

int Card::getManaCost()
{
  return mana_cost_;
}
