#include "PlayerZone.hpp"
#include "ZoneType.hpp"

PlayerZone::PlayerZone()
{
  for (int i = 0; i < 7; i++)
  {
    field_zone_.emplace_back(i + 1);
    battle_zone_.emplace_back(i + 1);
  }
}

Slot *PlayerZone::getSlot(ZoneType zone, int slot_id)
{
  auto &zoneVec = (zone == ZoneType::Battle) ? battle_zone_ : field_zone_;

  for (auto &slot : zoneVec)
    if (slot.getId() == slot_id)
      return &slot;

  return nullptr;
}

const Slot *PlayerZone::getSlot(ZoneType zone, int slot_id) const
{
  const auto &zoneVec = (zone == ZoneType::Battle) ? battle_zone_ : field_zone_;
  for (const auto &slot : zoneVec)
    if (slot.getId() == slot_id)
      return &slot;
  return nullptr;
}

bool PlayerZone::placeCreature(ZoneType zone, int slot_id, std::shared_ptr<Card> card)
{
  switch (zone)
  {
  case ZoneType::Battle:
    for (auto &slot : battle_zone_)
    {
      if (slot.getId() == slot_id)
      {
        if (!slot.placeCreature(card))
        {
          return false;
        }
        return true;
      }
    }
    break;

  case ZoneType::Field:
    for (auto &slot : field_zone_)
    {
      if (slot.getId() == slot_id)
      {
        if (!slot.placeCreature(card))
        {
          return false;
        }
        return true;
      }
    }
    break;

  default:
    return false;
    break;
  }

  return false;
}

bool PlayerZone::removeCreature(ZoneType zone, int slot_id)
{
  switch (zone)
  {
  case ZoneType::Battle:
    for (auto &slot : battle_zone_)
    {
      if (slot.getId() == slot_id)
      {
        slot.removeCreature();
        return true;
      }
    }
    break;

  case ZoneType::Field:
    for (auto &slot : field_zone_)
    {
      if (slot.getId() == slot_id)
      {
        slot.removeCreature();
        return true;
      }
    }
    break;

  default:
    return false;
    break;
  }

  return false;
}

std::shared_ptr<Card> PlayerZone::getAndRemoveCreature(ZoneType zone, int slot_index)
{
  switch (zone)
  {
  case ZoneType::Battle:
    for (auto &slot : battle_zone_)
    {
      if (slot.getId() == slot_index)
      {
        return slot.getAndRemoveCreature();
      }
    }
    break;

  case ZoneType::Field:
    for (auto &slot : field_zone_)
    {
      if (slot.getId() == slot_index)
      {
        return slot.getAndRemoveCreature();
      }
    }
    break;

  default:
    break;
  }
  return nullptr;
}

bool PlayerZone::isOccupied(ZoneType zone, int slot_id)
{

  switch (zone)
  {
  case ZoneType::Battle:
    for (auto &slot : battle_zone_)
    {
      if (slot.getId() == slot_id)
      {

        return slot.isOccupied();
      }
    }
    break;

  case ZoneType::Field:
    for (auto &slot : field_zone_)
    {
      if (slot.getId() == slot_id)
      {
        return slot.isOccupied();
      }
    }
    break;

  default:
    return false;
    break;
  }

  return false;
}

std::vector<std::string> PlayerZone::getPlayerZoneString(ZoneType zone)
{
  const int line_numbers = 4;
  std::vector<std::string> lines;
  std::string single_line;
  switch (zone)
  {
  case ZoneType::Battle:
    for (int i = 0; i < line_numbers; i++)
    {
      single_line = "B   ";
      for (auto &slot : battle_zone_)
      {
        single_line.append(slot.getSlotStrings().at(i));
        single_line.append(std::string(3, ' '));
      }
      single_line.append("B");
      lines.push_back(single_line);
    }
    break;

  case ZoneType::Field:
    for (int i = 0; i < line_numbers; i++)
    {
      single_line = "F   ";
      for (auto &slot : field_zone_)
      {
        single_line.append(slot.getSlotStrings().at(i));
        single_line.append(std::string(3, ' '));
      }
      single_line.append("F");
      lines.push_back(single_line);
    }
    break;
  }
  return lines;
}

bool PlayerZone::hasFieldSlot(int id)
{
  for (auto slot : field_zone_)
  {
    int slot_id = slot.getId();
    if (slot_id == id)
    {
      return true;
    }
  }
  return false;
}
