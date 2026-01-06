#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include "Game.h"
#include <iostream>
using namespace ftxui;

Element drawBoard(const Board &board, int cursorX, int cursorY)
{

    std::vector<Element> rows;
    for (int y = 0; y < Board::H; y++)
    {
        std::vector<Element> row;
        for (int x = 0; x < Board::W; x++)
        {
            const Cell &c = board.at(x, y);
            char ch = c.revealed ? '.' : '#';
            auto cell = text(std::string(1, ch));
            bool isCursor = (x == cursorX && y == cursorY);
            if (isCursor)
                cell = cell | inverted;
            row.push_back(cell);
        }
        rows.push_back(hbox(row));
    }
    return vbox(rows) | border;
}

int main()
{
    int cursorX = 0;
    int cursorY = 0;
    Game game;
    game.init();
    auto screen = ScreenInteractive::Fullscreen();

    auto renderer = Renderer([&]
                             { return center(
                                   vbox({text("Minesweeper") | bold | hcenter,
                                         drawBoard(game.getBoard(), cursorX, cursorY)})); });

    auto component = CatchEvent(renderer, [&](Event e)
                                {
                                    if (e == Event::ArrowLeft)
                                        cursorX--;
                                    if (e == Event::ArrowRight)
                                        cursorX++;
                                    if (e == Event::ArrowUp)
                                        cursorY--;
                                    if (e == Event::ArrowDown)
                                        cursorY++;

                                    cursorX = std::clamp(cursorX, 0, Board::W - 1);
                                    cursorY = std::clamp(cursorY, 0, Board::H - 1);

                                    if (e == Event::Return)
                                    {
                                        game.reveal(cursorX, cursorY);
                                    }

                                    if (e == Event::Escape)
                                    {
                                        screen.Exit();
                                    }

                                    return true; // 告诉 ftxui：事件已处理
                                });
    screen.Loop(component);
    // bool running = true;
    // while (!game.isOver())
    // {
    //     game.update();
    // }
    // std::cout << "Game Over.\n";

    return 0;
}