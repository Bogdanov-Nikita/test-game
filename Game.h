#pragma once

#include <cstddef>

#include "Array2D.h"
#include "Specification.h"

// Result of a player click.
enum class ClickResult {
    Ignored,   // clicked on a non-interactive field
    Selected,  // first cell of a move (re)selected
    Invalid,   // second click was not a valid move
    Moved,     // a chip was moved to an adjacent empty field
    Won,       // the move completed the puzzle
    Stuck,     // the board has no legal moves left
};

// Whole game state: board, rules, selection and score.
class Game {
public:
    static constexpr std::size_t kBoardSize = 5;
    static constexpr int kShuffleSteps = 300;

    Game();                     // starts with a random level
    explicit Game(unsigned int seed);

    void newLevel();            // a fresh random level
    void newLevel(unsigned int seed);

    ClickResult clickCell(Cell c);

    const Array2D& board() const { return board_; }
    const Specification& rules() const { return rules_; }

    bool hasSelection() const { return hasSelection_; }
    Cell selectedCell() const { return selected_; }
    bool won() const { return won_; }
    bool stuck() const;         // no legal moves and not won
    std::size_t moves() const { return moves_; }

private:
    bool hasAnyMove(const Array2D& board) const;

    Specification rules_;
    Array2D board_;
    Cell selected_{};
    bool hasSelection_ = false;
    bool won_ = false;
    std::size_t moves_ = 0;
};
