enum class CellContent
{
    Mine,
    Empty
};

struct Cell
{
    bool revealed = false;
    CellContent content = CellContent::Empty;
    int adjacentMines = 0;
};
