#include "Board.h"

Cell &Board::at(int x, int y)
{
    return cells[y][x];
}

const Cell &Board::at(int x, int y) const
{
    return cells[y][x];
}

void Board::placeMines(int mineCount)
{
    std::srand(std::time(nullptr));
    int placed = 0;
    while (placed < mineCount)
    {
        int x = std::rand() % W;
        int y = std::rand() % H;
        if (cells[y][x].content == CellContent::Empty)
        {
            cells[y][x].content = CellContent::Mine;
            placed++;
        }
    }
}

void Board::calculateAdjacents() // 每个空格周围雷的数量
{
    for (int y = 0; y < H; y++)
    {
        for (int x = 0; x < W; x++)
        {
            if (cells[y][x].content == CellContent::Mine)
                continue;
            int count = 0;
            for (int dy = -1; dy <= 1; dy++)
            {
                for (int dx = -1; dx <= 1; dx++)
                {
                    int nx = x + dx, ny = y + dy;
                    if (nx >= 0 && nx < W && ny >= 0 && ny < H)
                    {
                        if (cells[ny][nx].content == CellContent::Mine)
                        {
                            count++;
                        }
                    }
                }
            }
            cells[y][x].adjacentMines = count;
            // printf to test. ,how?
        }
    }
}