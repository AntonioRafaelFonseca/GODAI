#include "raylib.h"
#include "../assets/assets.hpp"
#include "screen.h"



// Definição das variáveis globais
ViewStackElement ViewStack[16];
FontSprite MainFont;
char getFontSpriteIndex(char c)
{
  switch (c)
  {
      case '0':
    return 0;
    break;


  case '1':
    return 1;
    break;


  case '2':
    return 2;
    break;


  case '3':
    return 3;
    break;


  case '4':
    return 4;
    break;


  case '5':
    return 5;
    break;


  case '6':
    return 6;
    break;


  case '7':
    return 7;
    break;


  case '8':
    return 8;
    break;


  case '9':
    return 9;
    break;


  case 'a':
    return 10;
    break;


  case 'b':
    return 11;
    break;


  case 'c':
    return 12;
    break;


  case 'd':
    return 13;
    break;


  case 'e':
    return 14;
    break;


  case 'f':
    return 15;
    break;


  case 'g':
    return 16;
    break;


  case 'h':
    return 17;
    break;


  case 'i':
    return 18;
    break;


  case 'j':
    return 19;
    break;


  case 'k':
    return 20;
    break;


  case 'l':
    return 21;
    break;


  case 'm':
    return 22;
    break;


  case 'n':
    return 23;
    break;


  case 'o':
    return 24;
    break;


  case 'p':
    return 25;
    break;


  case 'q':
    return 26;
    break;


  case 'r':
    return 27;
    break;


  case 's':
    return 28;
    break;


  case 't':
    return 29;
    break;


  case 'u':
    return 30;
    break;


  case 'v':
    return 31;
    break;


  case 'w':
    return 32;
    break;


  case 'x':
    return 33;
    break;


  case 'y':
    return 34;
    break;


  case 'z':
    return 35;
    break;


  case '!':
    return 36;
    break;


  case '?':
    return 37;
    break;


  case '#':
    return 38;
    break;


  case ' ':
    return 39;
    break;


  case ',':
    return 40;
    break;


  case '.':
    return 41;
    break;


  case '>':
    return 42;
    break;


  case '<':
    return 43;
    break;


  case ':':
    return 44;
    break;


  case '$':
    return 45;
    break;


  case '%':
    return 46;
    break;


  case '&':
    return 47;
    break;


  case '/':
    return 48;
    break;


  case '(':
    return 49;
    break;
    default:
      break;
  }
  return 38;
}


// MARK: ViewStack

ViewStackElementInfo::ViewStackElementInfo()
{
    this->x = 0;
    this->y = 0;
    this->w = 0;
    this->h = 0;
    this->text = nullptr;
}

ViewStackElementInfo::ViewStackElementInfo(int x, int y, int w, int h, u8* data, const char *txt)
{
    this->x = x;
    this->y = y;
    this->w = w;
    this->h = h;
    this->text = txt;
    this->data = data;
}

ViewStackElement::ViewStackElement()
{
    this->type = NULL_TYPE;
    this->info = ViewStackElementInfo();
}

ViewStackElement::ViewStackElement(ViewStackType t, ViewStackElementInfo inf)
{
    this->type = t;
    this->info = inf;
}

void ViewStackElement::draw()
{
    switch (this->type)
    {
      case TEXT_BOX:
        Rendering::RenderBox(*this);
        break;
      case TEXT:
        Rendering::RenderText(this->info, MainFont);
        break;
      case SLIDER:
        Rendering::RenderRange(*this);
        break;
    default:
        break;
    }
}

void FontSprite::Load(const char* filename)
{
    Image FullSpriteSheet = LoadImage(filename);
    if (FullSpriteSheet.data == nullptr) return;

    int imgW = FullSpriteSheet.width;
    this->count = imgW / 7;
    this->Sprites = new charSprite[this->count];

    for (int i = 0; i < this->count; i++)
    {
        Image img = ImageCopy(FullSpriteSheet);
        ImageCrop(&img, (Rectangle){ (float)(i * 7), 0.0f, 7.0f, 7.0f });

        Color *imgC = LoadImageColors(img);
        if (imgC)
        {
            for (int y = 0; y < 7; y++)
            {
                for (int x = 0; x < 7; x++)
                {
                    int pixelIdx = x + (y * 7);
                    this->Sprites[i].data[pixelIdx] = colors::getMappedColorV(imgC[pixelIdx]);
                }
            }
            UnloadImageColors(imgC);
        }
        UnloadImage(img);
    }

    UnloadImage(FullSpriteSheet);
}

void FontSprite::Unload()
{
    if (this->Sprites != nullptr)
    {
        delete[] this->Sprites;
        this->Sprites = nullptr;
    }
    this->count = 0;
}

// MARK: View Stack OP:

bool IsStackSorted()
{
  for(int i=0;i<14;i++) if(ViewStack[i].type > ViewStack[i+1].type) return false;
  return true;
}

void ViewStackOP::RemoveViewStackElement(u8 i)
{
    if (i < 16) ViewStack[i] = ViewStackElement();
}


void ViewStackOP::ReplaceViewStackElement(ViewStackElement Element, u8 i)
{
    if (i < 16) ViewStack[i] = Element;
}

void ViewStackOP::ClearViewStack()
{
    for (int i = 0; i < 16; i++)
    {
        ViewStack[i] = ViewStackElement();
    }
}
void ViewStackOP::SortViewStack()
{
  while (!IsStackSorted())
  {
    for(int i=0;i<14;i++) if(ViewStack[i].type > ViewStack[i+1].type)
    {
      ViewStackElement he = ViewStack[i];
      ViewStack[i] = ViewStack[i+1];
      ViewStack[i+1] = he;
    }
  }
  
}

void ViewStackOP::PushViewStackElement(ViewStackElement Element)
{
    for (int i = 0; i < 16; i++)
    {
        if (ViewStack[i].type == NULL_TYPE)
        {
            ViewStack[i] = Element;
            break; // Adiciona apenas uma vez e sai
        }
    }
}

ViewStackElement ViewStackOP::getViewStackElement(u8 i)
{
    if (i < 16) return ViewStack[i];
    return ViewStackElement();
}

void ViewStackOP::SetInfo(ViewStackElementInfo inf, char i)
{
  ViewStack[i].info = inf;
}

// MARK: Rendering:

void Rendering::RenderText(ViewStackElementInfo inf, FontSprite f)
{
    if (!inf.text || f.Sprites == nullptr || f.count == 0) return;

    int cursorX = inf.x;
    int cursorY = inf.y;

    for (int i = 0; inf.text[i] != '\0'; i++)
    {
        char c = inf.text[i];
        
        if (c == '\n')
        {
            cursorX = inf.x;
            cursorY += 8;
            continue;
        }

        int spriteIndex = getFontSpriteIndex(c);
        if (spriteIndex < 0 || spriteIndex >= f.count) 
        {
            spriteIndex = 0; // Fallback to safe first sprite
        }

        const charSprite sprite = f.Sprites[spriteIndex];

        for (int y = 0; y < 7; y++)
        {
            for (int x = 0; x < 7; x++)
            {
                u8 colorIdx = sprite.data[x + (y * 7)];
                if (colorIdx != 0)
                {
                    Pixel(cursorX + x, cursorY + y, colors::getUnmappedColor(colorIdx));
                }
            }
        }
        cursorX += 8;
    }
}


void Rendering::RenderBox(ViewStackElement e)
{
    int startX = e.info.x;
    int startY = e.info.y;
    int mw = startX + e.info.w;
    int mh = startY + e.info.h;

    for (int y = startY; y < mh; y++)
    {
        for (int x = startX; x < mw; x++)
        {
            // Opcional: Ignorar os 4 cantos exatos da caixa (para bordas arredondadas)
            bool isCorner = (x == startX && y == startY) ||
                           (x == mw - 1 && y == startY) ||
                           (x == startX && y == mh - 1) ||
                           (x == mw - 1 && y == mh - 1);

            if (isCorner)
            {
                continue; // Pula os cantos para arredondar a caixa
            }

            // Verifica se o pixel atual pertence às bordas da caixa
            bool isBorder = (x == startX || x == mw - 1 || y == startY || y == mh - 1);

            if (isBorder)
            {
                Pixel(x, y, colors::getUnmappedColor(1)); // Cor da borda
            }
            else
            {
                Pixel(x, y, colors::getUnmappedColor(3)); // Cor do fundo/preenchimento
            }
        }
    }
}

void Rendering::RenderRange(ViewStackElement e)
{
    int StartX = e.info.x;
    int StartY = e.info.y;

    int endX = StartX + e.info.w;
    int endY = StartY + e.info.h;

    int max = e.info.data[1];
    int curr = e.info.data[0];

    int endFilledX = StartX + ((curr * e.info.w)/max);
    /*
    max - w
    curr - x
    */
   for(int y = StartY;y < endY;y++)
   {
    for(int x = StartX;x < endX;x++)
    {
      bool isCorner = (
        (x==StartX && y==StartY) ^
        (x==endX-1 && y==endY-1) ^
        (x==StartX && y==endY-1) ^
        (x==endX-1 && y==StartY)
      );
      bool isBorder = (
        (x == StartX) ^
        (x == endX - 1) ^
        (y == StartY) ^
        (y == endY - 1)
      );
      if(isCorner) continue;
      if(isBorder) {
        Pixel(x, y, colors::getUnmappedColor(1));
        continue;
      }

      u8 c = 0;
      if(x<endFilledX) c = 3;
      else c = 2;
      if(!isCorner) Pixel(x, y, colors::getUnmappedColor(c));
    }
   }
}