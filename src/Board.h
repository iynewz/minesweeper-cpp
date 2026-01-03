#pragma once
#include "Cell.h"

class Board
{
public:
    static constexpr int W = 9;
    static constexpr int H = 9;

    Cell &at(int x, int y)
    {
        return cells[y][x];
    }
    const Cell &at(int x, int y) const
    {
        return cells[y][x];
    }

private:
    Cell cells[H][W];
};
