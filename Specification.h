#pragma once

#include <vector>

#include "Array2D.h"

// Identifiers of the fields on the board grid.
enum FieldId {
    kBlock = 1, // immovable block
    kChip1 = 2, // yellow chip
    kChip2 = 3, // orange chip
    kChip3 = 4, // red chip
    kEmpty = 5, // empty field a chip may move into
};

// A column that does not take part in the win condition.
constexpr int kSkipColumn = -1;

// Game rules: which pieces exist, how they move and what is the goal.
// Pure logic: no Windows types, easy to unit test.
class Specification {
public:
    int blockId = kBlock;
    int emptyId = kEmpty;
    std::vector<int> chipIds;        // movable chip identifiers
    std::vector<int> targetByColumn; // desired chip id per column (kSkipColumn = ignored)

    bool isChip(Cell c, const Array2D& board) const;
    bool isBlock(Cell c, const Array2D& board) const;
    bool isEmptyField(Cell c, const Array2D& board) const;

    // Strictly orthogonal neighbours (no diagonal and no "knight" jumps).
    bool areNeighbours(Cell a, Cell b) const;

    // A move: a chip into an adjacent empty field.
    bool canMove(Cell from, Cell to, const Array2D& board) const;

    // Win: every non-skipped column is filled with its target chip.
    bool isSolved(const Array2D& board) const;

private:
    bool isChipId(int id) const;
};
