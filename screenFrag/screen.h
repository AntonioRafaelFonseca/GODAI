#pragma once

#include "raylib.h"
#include "../assets/assets.hpp"

enum ViewStackType : u8
{
    TEXT_BOX,
    SLIDER,
    SELECTOR,
    TEXT,
    NULL_TYPE
};

struct ViewStackElementInfo
{
public:
    unsigned short x, y, w, h;
    const char *text;
    u8 *data;
    ViewStackElementInfo(int x, int y, int w, int h, u8* data, const char *txt);
    ViewStackElementInfo();
};

struct charSprite
{
    u8 data[7*7];
};

struct FontSprite
{
    charSprite *Sprites = nullptr;
    int count = 0;

    void Load(const char* filename);
    void Unload();
};

extern FontSprite MainFont;

struct ViewStackElement
{
public:
    ViewStackType type = NULL_TYPE;
    ViewStackElementInfo info;
    
    ViewStackElement(ViewStackType t, ViewStackElementInfo inf);
    ViewStackElement();
    void draw();
};

extern ViewStackElement ViewStack[16];

namespace ViewStackOP
{
    void RemoveViewStackElement(u8 i);
    void ReplaceViewStackElement(ViewStackElement Element, u8 i);
    void ClearViewStack();
    void SortViewStack();
    void PushViewStackElement(ViewStackElement Element);
    void SetInfo(ViewStackElementInfo inf, char i);
    ViewStackElement getViewStackElement(u8 i);
}

namespace Rendering
{
    inline void RenderText(ViewStackElementInfo inf, FontSprite f);
    inline void RenderBox(ViewStackElement e);
    inline void RenderRange(ViewStackElement e);
}