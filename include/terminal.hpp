#pragma once
#include "vector2int.hpp"

class Terminal
{
public:
    enum class Color : uint8_t
    {
        Red,
        Green,
        Yellow,
        Blue,
        Magenta,
        Cyan,
        White,
        Default

    };

    /// @brief Returns the ANSI string color code coresponding to `c`
    static const char *GetColorCode(const Color c);

    /// @brief Sets the foreground color of the terminal
    static void SetColor(const Color c);

    /// @brief Sets the cursor to the absolute coordinates (`x`,`y`)
    static void SetCursor(unsigned int x, unsigned int y);
    /// @brief Sets the cursor to the absolute coordinates described by `pos`
    /// @note If any components of the vector is less than 1, the cursor will be moved to the edge
    static void SetCursor(const Vector2Int &pos);

    /// @brief Moves the cursor by (`deltaX`, `deltaY`) relative to the cursor position
    /// @note The cursor is limited by the bounds of the screen
    static void MoveCursor(int deltaX, int deltaY);
    /// @brief Moves the cursor by `delta` relative to the cursor position
    /// @note The cursor is limited by the bounds of the screen
    static void MoveCursor(const Vector2Int &delta);

    /// @brief Stores the current position of the cursor, internal function of the terminal
    static void StoreCursor();
    /// @brief Resets the cursor to the position saved by `StoreCursor()`
    static void ResetCursor();

    /// @brief Clears everything after the cursor
    static void ClearFromCursor();
    /// @brief Clears everything up to the cursor
    static void ClearToCursor();
    /// @brief Clears the entire screen and moves the cursor to the stored position
    static void ClearScreen();

    /// @brief Setups the terminal to enter the alternate screen
    /// @warning Must call `ExitAlternateScreen()` if at any point this function was used !!
    static void EnterAlternatScreen();
    /// @brief Restores the terminal
    static void ExitAlternateScreen();

private:
    static constexpr const char *COLOR_CODES[] = {
        "\33[31m",
        "\33[32m",
        "\33[33m",
        "\33[34m",
        "\33[35m",
        "\33[36m",
        "\33[37m",
        "\33[0m",
    };
};