#pragma once

#include "raylib.h"
#include <iostream>
#include <cstring>
#include <vector>

#define SCALE 3

#define SCREEN_W 240
#define SCREEN_H 176

#define SCREEN_PADDING 10.f

#define SCREEN_TOTAL SCREEN_W*SCREEN_H

#define WINDOW_W ( SCREEN_W * SCALE ) + ( SCREEN_PADDING * 2 )
#define WINDOW_H ( SCREEN_H * SCALE ) + ( SCREEN_PADDING * 2 )

typedef unsigned char u8;
typedef unsigned short u16;


typedef unsigned char byte_U;
typedef signed   char byte_S;

typedef unsigned short word_U;
typedef signed   short word_S;

extern u8 Pixels[SCREEN_TOTAL];

namespace colors {
  
  inline Color Tp = {0, 0, 0, 0}; //
  inline Color SD = { 15, 56, 15, 255};
  inline Color Dk  = {48,98,48, 255}; //
  inline Color Md   = {139,172,15, 255};
  inline Color Lg = {155,188,15, 255};
  
  inline bool MatchesColor(Color a, Color b, int tolerance = 5) {
    return (
      std::abs(a.r - b.r) <= tolerance &&
      std::abs(a.g - b.g) <= tolerance &&
      std::abs(a.b - b.b) <= tolerance
    );
  }
  inline u8 getMappedColorV(Color c)
  {
    if (c.a == 0) return 0; // Skip transparent background pixels
    if (MatchesColor(c, colors::SD)) return 1;
    if (MatchesColor(c, colors::Dk)) return 2;
    if (MatchesColor(c, colors::Md)) return 3;
    if (MatchesColor(c, colors::Lg)) return 4;
    return 0;
  }

  inline Color getUnmappedColor(u8 uc)
  {
         if( uc == 0) return colors::Tp;
    else if( uc == 1) return colors::SD;
    else if( uc == 2) return colors::Dk;
    else if( uc == 3) return colors::Md;
    else if( uc == 4) return colors::Lg;
    std::cout << "\n[->] Color: " << (int)uc << " Can't be mapped";
    return colors::Tp;
  }
}


struct ImgSprite
{
  Color data[16*16];
};


inline void Pixel(int x, int y, Color c) {
  if (c.a == 0) return;
  if (x < 0 || x >= SCREEN_W || y < 0 || y >= SCREEN_H) return; // Add boundary check
  int i = x + (y * SCREEN_W);
  Pixels[i] = colors::getMappedColorV(c);
}

inline void Pixel(int i, Color c) {
  if (c.a == 0) return;
  if (i < 0 || i >= SCREEN_TOTAL) return; // Add boundary check
  Pixels[i] = colors::getMappedColorV(c);
}

inline void BG(u8 b)
{
  ClearBackground(colors::Lg);
  memset(Pixels, b, SCREEN_TOTAL);
}