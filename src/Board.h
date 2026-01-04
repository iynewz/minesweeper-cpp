#pragma once
#include "Cell.h"
#include <cstdlib> // rand()
#include <ctime>   // time()

class Board
{
public:
    static constexpr int MINE_COUNT = 10;
    static constexpr int W = 9;
    static constexpr int H = 9;

    void placeMines(int mineCount);
    void calculateAdjacents();

    Cell &at(int x, int y);
    const Cell &at(int x, int y) const;

private:
    Cell cells[H][W];
};
