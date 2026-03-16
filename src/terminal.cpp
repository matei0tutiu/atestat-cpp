#include "terminal.hpp"
#include "math.hpp"

const char *Terminal::GetColorCode(const Color c) { return COLOR_CODES[(uint8_t)c]; }

void Terminal::SetColor(const Terminal::Color c) { std::cout << Terminal::COLOR_CODES[(uint8_t)c]; }

void Terminal::SetCursor(unsigned int x, unsigned int y) { std::cout << "\033[" << x << ';' << y << 'H'; }

void Terminal::SetCursor(const Vector2Int &pos)
{
    SetCursor(Math::Max(0, pos.x), Math::Max(0, pos.y));
}

void Terminal::MoveCursor(int deltaX, int deltaY)
{
    if (deltaX > 0)
        std::cout << "\033[" << deltaX << 'C';
    else if (deltaX < 0)
        std::cout << "\033[" << -deltaX << 'D';

    if (deltaY > 0)
        std::cout << "\033[" << deltaY << 'A';
    else if (deltaY < 0)
        std::cout << "\033[" << -deltaY << 'B';
}

void Terminal::MoveCursor(const Vector2Int &delta)
{
    if (delta.x > 0)
        std::cout << "\033[" << delta.x << 'C';
    else if (delta.x < 0)
        std::cout << "\033[" << -delta.x << 'D';

    if (delta.y > 0)
        std::cout << "\033[" << delta.y << 'A';
    else if (delta.y < 0)
        std::cout << "\033[" << -delta.y << 'B';
}

void Terminal::StoreCursor() { std::cout << "\033[s"; }
void Terminal::ResetCursor() { std::cout << "\033[u"; }

void Terminal::ClearFromCursor() { std::cout << "\033[0J"; };
void Terminal::ClearToCursor() { std::cout << "\033[1J"; };
void Terminal::ClearScreen()
{
    std::cout << "\033[2J";
    ResetCursor();
}

void Terminal::EnterAlternatScreen()
{
    //* enter alternate screen buffer
    std::cout << "\033[?1049h";

    //* hides the cursor
    std::cout << "\033[?25l";

    SetCursor(1, 1);
}

void Terminal::ExitAlternateScreen()
{
    //* shows the cursor
    std::cout << "\033[?25h";

    //* exit alternate screen buffer
    std::cout << "\033[?1049l";
}