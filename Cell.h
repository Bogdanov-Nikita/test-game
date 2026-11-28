#pragma once

// Grid cell: row / column.
// Replaces the Win32 POINT in the game logic so the rules can be used
// (and unit tested) without any Windows headers.
struct Cell {
    int row = 0;
    int col = 0;

    bool operator==(const Cell& other) const { return row == other.row && col == other.col; }
    bool operator!=(const Cell& other) const { return !(*this == other); }
};
