#include "Game.h"
#include <iostream>
// 最小可运行扫雷
// 用户输入类似于
// "r 3 4"  → Action{Reveal, 3, 4}
// "f 2 5"  → Action{Flag, 2, 5}
enum class CellContent
{
    Mine,
    Empty
};

enum class CellState
{
    Hidden,
    Revealed,
    Flagged
};

int main()
{
    Game game;
    game.init();
    bool running = true;
    while (!game.isOver())
    {
        game.update();
    }
    std::cout << "Game Over.\n";

    return 0;
}