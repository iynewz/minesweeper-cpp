#pragma once
#include "Board.h"

struct GameState
{
    Board board;
    bool gameOver = false;
};

class Game
{
public:
    void init();
    void update();
    bool isOver() const;
    const Board &getBoard() const;
    
    void reveal(int x, int y);

private:
    GameState state;
    void revealArea(int x, int y);
};
