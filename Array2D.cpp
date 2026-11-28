#include <utility>

#include "Array2D.h"

Array2D::Array2D(int rows, int cols, int fill) {
    const int safeRows = rows > 0 ? rows : 0;
    const int safeCols = cols > 0 ? cols : 0;
    data_.resize(static_cast<std::size_t>(safeRows));
    for (auto& line : data_) {
        line.assign(static_cast<std::size_t>(safeCols), fill);
    }
}

Array2D::Array2D(std::vector<std::vector<int>> data) : data_(std::move(data)) {}

std::size_t Array2D::rows() const {
    return data_.size();
}

std::size_t Array2D::cols(std::size_t row) const {
    if (row >= data_.size()) return 0;
    return data_[row].size();
}

std::size_t Array2D::maxCols() const {
    std::size_t max = 0;
    for (const auto& line : data_) {
        if (line.size() > max) max = line.size();
    }
    return max;
}

int Array2D::valueAt(Cell c) const {
    if (c.row < 0) return kNoValue;
    const std::size_t row = static_cast<std::size_t>(c.row);
    if (row >= data_.size()) return kNoValue;
    const auto& line = data_[row];
    if (c.col < 0) return kNoValue;
    const std::size_t col = static_cast<std::size_t>(c.col);
    if (col >= line.size()) return kNoValue;
    return line[col];
}

void Array2D::setValue(Cell c, int value) {
    if (c.row < 0) return;
    const std::size_t row = static_cast<std::size_t>(c.row);
    if (row >= data_.size()) return;
    auto& line = data_[row];
    if (c.col < 0) return;
    const std::size_t col = static_cast<std::size_t>(c.col);
    if (col >= line.size()) return;
    line[col] = value;
}

bool Array2D::swapValues(Cell a, Cell b) {
    if (valueAt(a) == kNoValue || valueAt(b) == kNoValue) return false;
    std::swap(data_[a.row][a.col], data_[b.row][b.col]);
    return true;
}
