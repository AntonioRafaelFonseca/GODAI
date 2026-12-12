#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#define NOGDI   // Prevents Rectangle, DrawText, etc. collision
#define NOUSER  // Prevents ShowCursor, CloseWindow, LoadImage collision

#include <windows.h>

#include <raylib.h>
#include <iostream>
#include <cstring>

#include "assets/assets.hpp"
#include "assets/maps/main.hpp"
#include "Player/player.h"
#include "screenFrag/screen.h"
#include "screenFrag/font.hpp"

#include "rendering/renderHelper.hpp"

#include "Battling/battle.h"
#include "Battling/battler.h"

#include "lookup.hpp"

#define FPS 25

u8 Pixels[SCREEN_TOTAL] = { 0 };



bool CLEAR_BG = 1;

int GetRelevantKeyDown()
{
  if(IsKeyDown(KEY_A)) return KEY_A;
  if(IsKeyDown(KEY_LEFT_SHIFT)) return KEY_LEFT_SHIFT;
  
  if(IsKeyDown(KEY_UP)) return KEY_UP;
  if(IsKeyDown(KEY_DOWN)) return KEY_DOWN;
  if(IsKeyDown(KEY_LEFT)) return KEY_LEFT;
  if(IsKeyDown(KEY_RIGHT)) return KEY_RIGHT;
  return 0;
}

unsigned short GetPlayerSpriteIndex(Player p)
{
  if(!p.isMoving) return 8;
  switch (p.facing)
  {
  case 0:
    return 0;
    break;
  case 1:
    return 2;
    break;
  case 2:
    return 4;
    break;
  default:
    return 6;
    break;
  }
}


int main(int argc, char** argv)
{
  //.....Window Settings.....
  Beep(293, 500);
  Beep(293, 500);
  Beep(311, 500);
  Beep(329, 700);
  
  Beep(392, 500);
  Beep(329, 500);
  Beep(392, 500);
  Beep(329, 500);
  
  Beep(329, 400);
  Beep(311, 500);
  Beep(293, 500);
  
  Beep(440, 500);

  Beep(293, 500);
  Beep(293, 500);
  
  InitWindow(WINDOW_W, WINDOW_H, "Godai Rebirth");
  SetTargetFPS(FPS);
  GameStates GameState = MAIN_RUNNING;
  //.....Screen Settings.....
  pixelBuff = new Color[SCREEN_TOTAL];
  ScreenBuffImage = GenImageColor(SCREEN_W, SCREEN_H, BLACK);
  
  ScreenBuffTexture = LoadTextureFromImage(ScreenBuffImage);
  ScreenBuffTexture.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
  SetTextureFilter(ScreenBuffTexture, TEXTURE_FILTER_POINT);

  UnloadImage(ScreenBuffImage);


  // .....Camera Settings.....
  
  Camera2D CAMERA = { 0 };
  CAMERA.zoom = 1;
  
  // .....Map Setings....
  Map MAP;
  MAP.Load("assets/maps/FirstForest/map.tmx");
  
  CPUCacheSheet Sheet;
  Texture2D SheetTexture = LoadTexture("assets\\maps\\firstForest\\spritesheet.png");

  Sheet.Load(SheetTexture);
  
  // .....Player Settings.....
  Player player = Player("Player/Player.png", 0, 0, 16);
  u8 Ticks = 0;
  
  //.....UI Settings.....
  MainFont.Load("screenFrag/fonts/mainF.png");
  ViewStackOP::ClearViewStack();

  
  std::cout << "main.cpp just before main loop btw holding 'T' alterates turbo mode aka sets FPS to 120";
  bool TURBO = 0;
  // MARK: | Main Loop
  while (!WindowShouldClose() && GameState != GAME_ENDED)
  {
    if(IsKeyPressed(KEY_S))
    {
      Battler playerBattler = Battler(FIRE);
      Battler enemyBattler = Battler(WATER);
      StartBattle(playerBattler, enemyBattler); // Both are named variables (lvalues)
    }
    if(IsKeyPressed(KEY_T))
    {
      if(TURBO)
      {
        SetTargetFPS(FPS);
      }
      else
      {
        SetTargetFPS(1);
      }
      
      TURBO = !TURBO;
    }
    
    BeginDrawing();
    //MAIN:
    BG(4);

    if(GameState == MAIN_RUNNING)
    {
      BG(4);
      player.update(GetRelevantKeyDown(), Ticks, MAP);
      player.updateCam(CAMERA);
    }
    
    MAP.DrawToSoftwareBuffer(Sheet, CAMERA);
    player.draw(GetPlayerSpriteIndex(player), Ticks);

    if(GameState == MAIN_STOPED)
    {
      // ADD: menu
    }
    for(int i=0;i<16;i++)
    {
      if(ViewStack[i].type != NULL_TYPE) ViewStack[i].draw();
    }
    
    RenderPixels(pixelBuff);
    
    DrawFPS(0, 0);
    EndDrawing();
  }
  unloadTable(ADV_TABLE);
  MainFont.Unload();
  Sheet.Unload();
  MAP.Unload();
  delete [] pixelBuff;
  return 0;
}