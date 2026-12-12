#pragma once

#include <raylib.h>
#include "../assets/assets.hpp"

struct LetterData
{
    u8 data[7 * 7];
};

struct Letters
{
    LetterData letters[128]; // Stack-allocated fixed map for ASCII characters

    void LoadLetterSpriteSheet(const char* filepath)
    {
        Image fullSheet = LoadImage(filepath);
        if (fullSheet.data == nullptr) return;

        int imgW = fullSheet.width;
        int stepX = 7;
        int maxChars = imgW / stepX;

        for (int i = 0; i < maxChars && i < 128; i++)
        {
            Image img = ImageCopy(fullSheet);
            ImageCrop(&img, (Rectangle){ (float)(i * stepX), 0.0f, (float)stepX, 7.0f });
            
            Color *imgC = LoadImageColors(img);
            if (imgC)
            {
                for (int y = 0; y < 7; y++)
                {
                    for (int x = 0; x < 7; x++)
                    {
                        int srcIndex = x + (y * stepX);
                        int dstIndex = x + (y * 7);
                        letters[i].data[dstIndex] = colors::getMappedColorV(imgC[srcIndex]);
                    }
                }
                UnloadImageColors(imgC);
            }
            UnloadImage(img);
        }
        UnloadImage(fullSheet);
    }

    LetterData getLetter(u8 ch) const
    {
        if (ch < 128) return letters[ch];
        return letters[0];
    }
};