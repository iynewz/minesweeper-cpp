#include "Game.h"
#include <iostream>

void printBoard(const Board &board)
{
    for (int y = 0; y < Board::H; y++)
    {
        for (int x = 0; x < Board::W; x++)
        {
            std::cout << (board.at(x, y).revealed ? '.' : '#') << " ";
        }
        std::cout << "\n";
    }
    return;
}
void Game::init()
{
    state.gameOver = false;
}

void Game::update()
{
    printBoard(state.board);

    int x, y;
    std::cout << "Enter x, y: ";
    std::cin >> x >> y;
    if (x >= 0 && x < Board::W && y >= 0 && y < Board::H)
    {
        state.board.at(x, y).revealed = true;
    }

    state.gameOver = true; // 暂时结束
}

bool Game::isOver() const
{
    return state.gameOver;
}