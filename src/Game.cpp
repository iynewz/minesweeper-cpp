#include "Game.h"
#include <iostream>

void printBoard(const Board &board)
{
    for (int y = 0; y < Board::H; y++)
    {
        for (int x = 0; x < Board::W; x++)
        {
            const Cell &cell = board.at(x, y);
            if (!cell.revealed)
            {
                std::cout << "# ";
            }
            else if (cell.content == CellContent::Mine)
            {
                std::cout << "* ";
            }
            else if (cell.adjacentMines > 0)
            {
                std::cout << cell.adjacentMines << " ";
            }
            else
            {
                std::cout << ". ";
            }
        }
        std::cout << "\n";
    }
    return;
}
void Game::init()
{
    state.gameOver = false;
    state.board.placeMines(state.board.MINE_COUNT);
    state.board.calculateAdjacents();
}

// void Game::update()
// {
//     printBoard(state.board);

//     int x, y;
//     std::cout << "Enter x, y: ";
//     std::cin >> x >> y;
//     if (x < 0 || x >= Board::W || y < 0 || y >= Board::H)
//         return;

//     Cell &cell = state.board.at(x, y);
//     if (cell.revealed)
//     {
//         return;
//     }

//     if (cell.content == CellContent::Mine)
//     {
//         state.gameOver = true;
//         return;
//     }
//     revealArea(x, y);
// }

bool Game::isOver() const
{
    return state.gameOver;
}

void Game::reveal(int x, int y)
{
    if (x < 0 || x >= Board::W || y < 0 || y >= Board::H)
        return;

    Cell &cell = state.board.at(x, y);

    if (cell.revealed)
        return;

    if (cell.content == CellContent::Mine)
    {
        cell.revealed = true;
        state.gameOver = true;
        return;
    }

    revealArea(x, y);
}

void Game::revealArea(int x, int y)
{
    // flood fill
    if (x < 0 || x >= Board::W || y < 0 || y >= Board::H)
        return;
    Cell &cell = state.board.at(x, y);
    if (cell.revealed)
        return;
    if (cell.content == CellContent::Mine)
        return;

    cell.revealed = true;

    if (cell.adjacentMines > 0)
        return;
    for (int dy = -1; dy <= 1; dy++)
    {
        for (int dx = -1; dx <= 1; dx++)
        {
            if (dx == 0 && dy == 0)
                continue;
            revealArea(x + dx, y + dy);
        }
    }
}

const Board &Game::getBoard() const
{
    return state.board;
}