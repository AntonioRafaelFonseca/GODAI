#pragma once

#ifdef VOID
#undef VOID
#endif

#ifndef MOVES_HPP
#define MOVES_HPP


#include <cstdint>
#include "raylib.h"

typedef unsigned char u8;


#define STATUS_NEUTRAL 0b10000000 // 128
#define STATUS_STRONG 0b11000000  // 192
#define STATUS_WEAK 0b01000000    //  64


#define MAX_BASE_DAMAGE 253
#define FULL_HIT_CHANCE 15

#define ADVANTAGE 2
#define NEUTRAL_ADV 1
#define WEAKNESS 0

enum ElementType : u8
{
  NULL_ELEMENT,
  FIRE,
  WATER,
  EARTH,
  WIND,
  VOID
};


enum SpecialAtackEffects : u8
{
  NONE,     // guess what dumbass
  INHIBIT, // inhibits Elemental Powers ex: if a water elm is inhibited it wont deal special damage to a fire elm
  HOLD    // holds the enemy for 1-3 turns
};



struct move
{
  ElementType type = NULL_ELEMENT;
  u8 base_and_cost = 0; // 0 0 0 0 0 0 | 0 0
               //     0-> 63   |  0 -> 3
  u8 chances = 0; // 4 lsb normal chance | 4 msb scpecial chance
  SpecialAtackEffects effect = NONE;
  move(ElementType t, u8 base=MAX_BASE_DAMAGE, u8 cost=1, SpecialAtackEffects effect=NONE, u8 hitchance=FULL_HIT_CHANCE, u8 specialEffectchance=FULL_HIT_CHANCE)
  {
    this->type =t;
    this->base_and_cost = (base << 2) + cost%3;
    this->chances = (specialEffectchance << 4) + hitchance%FULL_HIT_CHANCE;
  }
  move() {};
};

struct BattlerInfo
{
  u8 FrontSprite[20*20];
  u8 BackSprite[20*10];
  
  u8 speed;
  u8 attack;
  u8 defense;
  u8 essence;

  SpecialAtackEffects state;
};

namespace MOVES
{
  inline move FIRE_BREATH = move(FIRE, 10, 2, HOLD);
  inline move FIRE_BLOW_TORCH = move(FIRE, 10, 2);

  inline move WATER_PISTOL = move(WATER, 10, 2, HOLD);
  inline move WATER_SPLASH = move(WATER, 10, 2);
  
  inline move EARTH_HEAD_STONE = move(EARTH, 10, 2, HOLD);
  inline move EARTH_SAND_KICK = move(EARTH, 10, 2);

  inline move AIR_FAN = move(WIND, 10, 2, HOLD);
  inline move AIR_TORNADO = move(WIND, 10, 2);
  
  inline move PUSH = move(NULL_ELEMENT, 10, 2);

};

#endif