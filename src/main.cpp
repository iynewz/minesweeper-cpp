#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include "Game.h"
#include <iostream>
using namespace ftxui;

Element drawCell(const Cell &c, bool isCursor)
{
    std::string s = "  ";

    if (!c.revealed)
    {
        s = " #";
    }
    else if (c.content == CellContent::Mine)
    {
        s = " *";
    }
    else if (c.adjacentMines > 0)
    {
        s = " " + std::to_string(c.adjacentMines);
    }
    else
    {
        s = " .";
    }

    auto e = text(s);
    if (isCursor)
        e = e | inverted;

    return e;
}

Element drawBoard(const Board &board, int cursorX, int cursorY)
{

    std::vector<Element> rows;
    for (int y = 0; y < Board::H; y++)
    {
        std::vector<Element> row;
        for (int x = 0; x < Board::W; x++)
        {
            const Cell &c = board.at(x, y);
            row.push_back(drawCell(c, x == cursorX && y == cursorY));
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

                                    return true; });
    screen.Loop(component);

    return 0;
}