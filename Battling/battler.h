#pragma once

#include "raylib.h"

#include "moves.hpp"
#include "../rendering/renderHelper.hpp"



inline u8 readChance(u8 byte, bool lsb =0);


class Battler
{
  public:
  BattlerInfo info;
  ElementType type;
  move moves[3];
  Battler(ElementType t); // Element Type only
  Battler();
  u8 getBaseAttackDamage(u8 moveIndex);
  u8 getBaseAttackCost(u8 moveIndex);
};