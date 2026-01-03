#include "Board.h"

Cell &Board::at(int x, int y)
{
    return cells[y][x];
}

const Cell &Board::at(int x, int y) const
{
    return cells[y][x];
}