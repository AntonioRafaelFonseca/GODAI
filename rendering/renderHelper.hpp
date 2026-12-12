#pragma once

#ifdef ERROR
#undef ERROR
#endif

#include "../assets/assets.hpp"

extern bool CLEAR_BG;
inline Color* pixelBuff;

inline Image ScreenBuffImage;
inline Texture2D ScreenBuffTexture;

enum GameStates{
  MAIN_RUNNING,
  MAIN_STOPED,
  GAME_ENDED
};
inline GameStates GameState;

enum SHAKETYPE
{
  EARTQUAKE = 0,
  ERROR = 1
};

struct ShakeableCam
{
  u8 screenOffsetX = 0x00;
  u8 screenOffsetY = 0x00;
  u8 Shaking = 0;
};


inline ShakeableCam SHKcam;

inline void ResetCameraShakeOffsets()
{
  SHKcam.screenOffsetX = 0x00;
  SHKcam.screenOffsetY = 0x00;
}
inline void StartShake()
{
  SHKcam.screenOffsetX = -3;
  SHKcam.screenOffsetY = -3;
}
inline void CameraShakeOffsets(SHAKETYPE t=ERROR)
{
  StartShake();
  if(t==ERROR)
  {
    u8 off = rand()%10;
    SHKcam.screenOffsetX += off;
    off = rand()%10;
    SHKcam.screenOffsetY += off;
    return;
  }
  u8 off = rand()%3;
  SHKcam.screenOffsetX += off;
  off = rand()%3;
  SHKcam.screenOffsetY += off;
}

inline void SHAKE(u8 ticks) // 1 tick ~= 1/25 s or 40 ms
{
  SHKcam.Shaking = ticks;
}

inline u8& GetCamShake()
{
  return SHKcam.Shaking;
}



// MARK: Pixels

inline void clearColorBuff(Color pixelBuf[SCREEN_TOTAL])
{
  memset(pixelBuf, 0, sizeof(Color) * SCREEN_TOTAL);
}

inline void RenderPixels(Color* pixelBuff)
{
  if(GetCamShake() > 0)
  {
    CameraShakeOffsets(ERROR);
    GetCamShake()--;
    if(GetCamShake() == 0)
    {
      ResetCameraShakeOffsets();
    }
  }
  clearColorBuff(pixelBuff);
  for(int i=0;i<SCREEN_TOTAL;i++)
  {
    pixelBuff[i] = colors::getUnmappedColor(Pixels[i]);
  }
  UpdateTexture(ScreenBuffTexture, pixelBuff);
  DrawTextureEx(ScreenBuffTexture, { SCREEN_PADDING + (signed char)SHKcam.screenOffsetX, SCREEN_PADDING + (signed char)SHKcam.screenOffsetY }, 0.f, SCALE, WHITE);
}

// MARK: Animation:
enum AnimationType
{
  LEFT_RIGTH,
  CHECKER
};


#define FUNCTION_INTERRUPTED 1;
#define FUNCTION_NOT_INTERRUPTED 0;

class Animation {
  public:
  // AnimationType type = static_cast<AnimationType>(rand()%2);
  AnimationType type = LEFT_RIGTH;
  int steps = 0;
  u8 data0 = 0;
  u8 data1 = 0;

  void Play()
  {
    CLEAR_BG = 0;
    this->data0 = 0;

    while(1)
    {
      if(WindowShouldClose() || this->data0 >= SCREEN_W)
      {
        GameState = GAME_ENDED;
        return;
      }
      for(int i=0;i<5;i++){
        for(int y=0;y<SCREEN_H;y++)
        {
          Pixel(this->data0, y, colors::Dk);
        }

        this->data0+=1;
      }
      BeginDrawing();
      RenderPixels(pixelBuff);
      EndDrawing();
    }
    CLEAR_BG = 1;
    return;
  }
};
