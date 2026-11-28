#include <cstddef>
#include <cstdlib>

#include "Specification.h"

bool Specification::isChipId(int id) const {
    for (int chip : chipIds) {
        if (chip == id) return true;
    }
    return false;
}

bool Specification::isChip(Cell c, const Array2D& board) const {
    return isChipId(board.valueAt(c));
}

bool Specification::isBlock(Cell c, const Array2D& board) const {
    return board.valueAt(c) == blockId;
}

bool Specification::isEmptyField(Cell c, const Array2D& board) const {
    return board.valueAt(c) == emptyId;
}

bool Specification::areNeighbours(Cell a, Cell b) const {
    const int dr = std::abs(a.row - b.row);
    const int dc = std::abs(a.col - b.col);
    return (dr == 1 && dc == 0) || (dr == 0 && dc == 1);
}

bool Specification::canMove(Cell from, Cell to, const Array2D& board) const {
    return areNeighbours(from, to) && isChip(from, board) && isEmptyField(to, board);
}

bool Specification::isSolved(const Array2D& board) const {
    for (std::size_t col = 0; col < targetByColumn.size(); ++col) {
        if (targetByColumn[col] == kSkipColumn) continue;
        for (std::size_t row = 0; row < board.rows(); ++row) {
            const Cell c{static_cast<int>(row), static_cast<int>(col)};
            if (board.valueAt(c) != targetByColumn[col]) return false;
        }
    }
    return true;
}
