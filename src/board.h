#pragma once
#include <cctype>
#include <stdexcept>
#include <string>

// A rows x cols grid of lowercase letters, stored row by row.
// Cell index = r * cols + c.
class Board {
public:
    Board(int rows, int cols, const std::string& letters)
        : rows_(rows), cols_(cols), cells_(letters) {
        if (rows <= 0 || cols <= 0)
            throw std::invalid_argument("board dimensions must be positive");
        if (static_cast<int>(letters.size()) != rows * cols)
            throw std::invalid_argument("letters length must equal rows*cols");
        for (char& ch : cells_) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            if (ch < 'a' || ch > 'z')
                throw std::invalid_argument("board letters must be a-z");
        }
    }

    int rows() const { return rows_; }
    int cols() const { return cols_; }
    char at(int r, int c) const { return cells_[r * cols_ + c]; }

private:
    int rows_, cols_;
    std::string cells_;
};