#include "../assets/maps/main.hpp"
#include "player.h"
#include <iostream>

#include "../rendering/renderHelper.hpp"

SpriteSheet LoadPlayerSpriteSheet(const char *filepath, int Xstep)
{
    Image FullSpriteSheet = LoadImage(filepath);
    SpriteSheet spriteSheet = { 0 };

    if (FullSpriteSheet.data == nullptr) return spriteSheet;

    int imgW = FullSpriteSheet.width;
    int count = imgW / Xstep;

    for (int i = 0; i < count && i < 16; i++)
    {
        Image img = ImageCopy(FullSpriteSheet);
        ImageCrop(&img, (Rectangle){ (float)(i * Xstep), 0.0f, (float)Xstep, 16.0f });
        
        Color *imgC = LoadImageColors(img);
        if (imgC)
        {
            for (int j = 0; j < 16 * Xstep; j++)
            {
                spriteSheet.Sprite[i][j] = colors::getMappedColorV(imgC[j]);
            }
            UnloadImageColors(imgC);
        }
        
        if (i == count - 1)
        {
            spriteSheet.w = Xstep;
            spriteSheet.h = 16;
        }
        UnloadImage(img);
    }
    
    UnloadImage(FullSpriteSheet);
    return spriteSheet;
}

Player::Player(const char* filepath, int mapX, int mapY, int tileS)
{
    this->SpriteSheet = LoadPlayerSpriteSheet(filepath);
    this->x = mapX * tileS;
    this->y = mapY * tileS;
    this->vx = 0;
    this->vy = 0;
}

void Player::updateCam(Camera2D& cam)
{
    cam.target = (Vector2){ (float)this->x, (float)this->y };
    cam.offset = (Vector2){ SCREEN_W / 2.0f, SCREEN_H / 2.0f };
}

void Player::draw(unsigned short i, u8 GlobalTick)
{
    u8 frameOffset = (i != 8) ? ((GlobalTick % 8 <= 4) ? 1 : 0) : 0;
    int spriteIdx = i + frameOffset;
    if (spriteIdx >= 16) spriteIdx = 0;

    for (int iy = 0; iy < this->SpriteSheet.h; iy++)
    {
        for (int ix = 0; ix < this->SpriteSheet.w; ix++)
        {
            int pixelIdx = ix + (iy * this->SpriteSheet.w);
            u8 mappedColor = this->SpriteSheet.Sprite[spriteIdx][pixelIdx];
            
            // Render player relative to screen center
            int drawX = (SCREEN_W / 2 - 8) + ix;
            int drawY = (SCREEN_H / 2 - 8) + iy;
            
            Pixel(drawX, drawY, colors::getUnmappedColor(mappedColor));
        }
    }
}

void Player::update(unsigned short keyPressed, u8& GlobalTick, Map m)
{
    if (this->moveCount == 0)
    {
        this->isMoving = false;
    }
    
    switch (keyPressed)
    {
        case KEY_UP:    ChageYBy(-1, m); break;
        case KEY_DOWN:  ChageYBy(1, m);  break;
        case KEY_LEFT:  ChageXBy(-1, m); break;
        case KEY_RIGHT: ChageXBy(1, m);  break;
        default: break;
    }

    if (this->isMoving)
    {
        GlobalTick++;
        this->x += vx;
        this->y += vy;
        this->moveCount--;
    }
}
void Player::ChageXBy(int dir, Map& m)
{
    if (!this->isMoving)
    {
        int targetX = this->x + (dir * 16);
        int targetY = this->y;

        // Check for collision before moving
        if (m.IsSolidAt(targetX, targetY)) {
            SHAKE(6);
            return;
        }

        this->moveCount = 16;
        this->vx = dir;
        this->vy = 0;
        this->isMoving = true;
        this->facing = (dir == 1) ? 3 : 2;
    }
}

void Player::ChageYBy(int dir, Map& m)
{
    if (!this->isMoving)
    {
        int targetX = this->x;
        int targetY = this->y + (dir * 16);

        // Check for collision before moving
        if (m.IsSolidAt(targetX, targetY))
        {
          SHAKE(6);
          return;
        }

        this->moveCount = 16;
        this->vy = dir;
        this->vx = 0;
        this->isMoving = true;
        this->facing = (dir == 1) ? 0 : 1;
    }
}