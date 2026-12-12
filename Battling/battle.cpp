#include "battle.h"
#include "string"

#include "../screenFrag/screen.h"

Battle::Battle()
{
  this->player = Battler(NULL_ELEMENT);
  this->NPC = Battler(NULL_ELEMENT);
}

void Battle::Start(Battler& p, Battler& n)
{
  Animation a;
  a.Play();
  BG(4);

  ViewStackElementInfo box1info(10, 10, 100, 45, nullptr, nullptr);
  ViewStackElement Box1(TEXT_BOX, box1info);
  
  std::string hpStr = "HP:" + std::to_string(n.info.essence);
  ViewStackElementInfo text1info(10, 10, 100, 45, nullptr, hpStr.c_str());
  ViewStackElement Text1(TEXT, text1info);

  std::string sliderData = std::to_string(n.info.essence);
  ViewStackElementInfo slider1info(11, 30, 98, 5, (u8*)sliderData.c_str(), nullptr);
  ViewStackElement Slider1(SLIDER, slider1info);

  ViewStackOP::PushViewStackElement(Text1);
  ViewStackOP::PushViewStackElement(Slider1);
  ViewStackOP::PushViewStackElement(Box1);

  ViewStackOP::SortViewStack();
  while(n.info.essence <= 0 || p.info.essence <= 0)
  {
    if(IsKeyDown(KEY_E)) return;
    if(WindowShouldClose())
    {
      GameState = GAME_ENDED;
      return;
    }
    for(int i=0;i<16;i++)
    {
      ViewStack[i].draw();
    }
    BeginDrawing();
    RenderPixels(pixelBuff);
    EndDrawing();
  }
}

void StartBattle(Battler& b1, Battler& b2)
{
  Battle b;
  b.Start(b1, b2);
}