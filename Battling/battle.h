#pragma once

#include "battler.h"
#include "raylib.h"

#include "../assets/assets.hpp"
#include "../rendering/renderHelper.hpp"

class Battle
{
  public:
  Battler player;
  Battler NPC;
  Battle();
  void Start(Battler& p, Battler& n);
};

void StartBattle(Battler& b1, Battler& b2);