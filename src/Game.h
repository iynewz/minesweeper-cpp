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

private:
    GameState state;
    void revealArea(int x, int y);
};
