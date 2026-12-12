#pragma once

#include <string>
#include <vector>


struct value
{
  std::string x;
  std::string y;
  short v;

  value(const std::string& x, const std::string& y, short v)
      : x(x), y(y), v(v)
  {
  }
  value(const std::string& x, const std::string& y, int v)
      : x(x), y(y), v(v)
  {
  }
};

class Table
{
public:
  std::vector<value> values;

  Table(const std::vector<value>& TableValues)
      : values(TableValues)
  {}

  unsigned char LookUp(const std::string& X, const std::string& Y) const
  {
      for (const auto& item : values)
      {
          if (item.x == X && item.y == Y)
          {
              return item.v;
          }
      }

      return 0;
  }

  ~Table() = default;
};

void unloadTable(Table* ptr)
{
  delete ptr;
}

Table* LoadTable(const std::vector<value>& TableValues)
{
  return new Table(TableValues);
}

short LookUp(Table* Table_ptr, const std::string& X, const std::string& Y)
{
  return Table_ptr->LookUp(X, Y);
}


Table *ADV_TABLE = LoadTable(
  {
    {"FIRE", "FIRE",   0},
    {"FIRE", "WATER", -1},
    {"FIRE", "EARTH", -1},
    {"FIRE", "WIND",   1},
    {"FIRE", "VOID",  -1},

    {"WATER", "FIRE",  1},
    {"WATER", "WATER", 0},
    {"WATER", "EARTH", -1},
    {"WATER", "WIND", 0},
    {"WATER", "VOID", -1},

    {"EARTH", "FIRE", 1},
    {"EARTH", "WATER", 1},
    {"EARTH", "EARTH", 0},
    {"EARTH", "WIND", -1},
    {"EARTH", "VOID", -1},

    {"WIND", "FIRE", -1},
    {"WIND", "WATER", 1},
    {"WIND", "EARTH", 1},
    {"WIND", "WIND", 0},
    {"WIND", "VOID", -1},

    {"VOID", "FIRE", -1},
    {"VOID", "WATER", -1},
    {"VOID", "EARTH", -1},
    {"VOID", "WIND", -1},
    {"VOID", "VOID", 0}
  }
);

inline char getAdv(std::string X, std::string Y)
{
  return LookUp(ADV_TABLE, X, Y);
}
