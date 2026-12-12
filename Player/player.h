#pragma once

#include "../assets/maps/main.hpp"

struct SpriteSheet
{
  u8 Sprite[16][16*16];
  int w; //individual
  int h; //individual
};

SpriteSheet LoadPlayerSpriteSheet(const char *filepath, int Xstep=16);


class Player
{
  public:
  SpriteSheet SpriteSheet;
  int x, y;
  int vx, vy;
  u8 facing = 0;
  /*
  0-> down
  1-> up
  2-> left
  >=3-> rigth
  */

  bool isMoving = 0;
  u8 moveCount = 16;

  Player(const char* filepath, int mapX, int mapY, int tileS=16);

  void draw(unsigned short i,u8 GlobalTick);
  void update(unsigned short keyPressed, u8& GlobalTick, Map m);

  void ChageXBy(int tiles, Map& m);
  void ChageYBy(int tiles, Map& m);

  void updateCam(Camera2D& cam);
};