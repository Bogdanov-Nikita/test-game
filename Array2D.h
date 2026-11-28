#pragma once

#include <cstddef>
#include <vector>

#include "Cell.h"

// 2D integer grid (jagged rows, as in the original implementation).
// All accessors are bounds-checked: out-of-range cells return kNoValue.
class Array2D {
public:
    // Value returned by valueAt() for cells outside of the grid.
    static constexpr int kNoValue = -1;

    Array2D() = default;

    Array2D(int rows, int cols, int fill = kNoValue);
    Array2D(std::vector<std::vector<int>> data);

    std::size_t rows() const;
    std::size_t cols(std::size_t row) const;
    std::size_t maxCols() const;

    int valueAt(Cell c) const;
    void setValue(Cell c, int value);
    // Swaps the values of two cells. Returns false if either cell is out of range.
    bool swapValues(Cell a, Cell b);

private:
    std::vector<std::vector<int>> data_;
};
