#include "battler.h"
#include "raylib.h"

#include "../assets/assets.hpp"
#include "moves.hpp"

u8 readChance( u8 byte, bool lsb )
{
  if(lsb)
  {
    return ( byte & 0x0F ) * 17;
  }
  return ( ( byte & 0xF0 ) >> 4 ) * 17;
}

Battler::Battler()
{
  this->moves[0] = MOVES::PUSH;
  this->moves[1] = MOVES::PUSH;
  this->moves[2] = MOVES::PUSH;

  this->info.speed = STATUS_NEUTRAL;
  this->info.attack = STATUS_NEUTRAL;
  this->info.defense = STATUS_NEUTRAL;
}
Battler::Battler(ElementType t)
{
  this->moves[0] = MOVES::PUSH;
  this->moves[1] = MOVES::PUSH;
  this->moves[2] = MOVES::PUSH;
  
  switch (t)
  {
    case NULL_ELEMENT:
      this->info.speed = STATUS_NEUTRAL;
      this->info.attack = STATUS_NEUTRAL;
      this->info.defense = STATUS_NEUTRAL;
    break;
      case FIRE:
      this->info.speed = STATUS_NEUTRAL   + rand()%30;
      this->info.attack = STATUS_STRONG   + rand()%30;
      this->info.defense = STATUS_WEAK    + rand()%30;
    break;
    case WATER:
      this->info.speed = STATUS_NEUTRAL   + rand()%30;
      this->info.attack = STATUS_WEAK     + rand()%30;
      this->info.defense = STATUS_STRONG  + rand()%30;
    break;

    case EARTH:
      this->info.speed = STATUS_WEAK      + rand()%30;
      this->info.attack = STATUS_NEUTRAL  + rand()%30;
      this->info.defense = STATUS_STRONG  + rand()%30;
    break;
    case WIND:
      this->info.speed = STATUS_STRONG    + rand()%30;
      this->info.attack = STATUS_WEAK     + rand()%30;
      this->info.defense = STATUS_NEUTRAL + rand()%30;
    break;
    case VOID:
      this->info.speed = STATUS_STRONG    + rand() % 163;
      this->info.attack = STATUS_STRONG   + rand() % 163;
      this->info.defense = STATUS_STRONG  + rand()% 163;
    break;
  
  default:
    std::cerr << "\n\n---------------------Not Valid Element Type: " << (int)t << " exiting the program---------------------";
    exit(EXIT_FAILURE);
    break;
  }
}

u8 Battler::getBaseAttackCost(u8 moveIndex)
{
  return this->moves[moveIndex].base_and_cost & 0b00000011;
}

u8 Battler::getBaseAttackDamage(u8 moveIndex)
{
  return (this->moves[moveIndex].base_and_cost & 0b11111100) >> 2;
}