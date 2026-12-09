#include "grid.h"

#include <cassert>
#include <cstring>      // std::memcpy, std::memset

Grid::Grid(int width, int height, char fill_char)
    : width_(width), height_(height), cells_(nullptr) {
    assert(width > 0 && height > 0 && "Grid: width and height must be positive");
    cells_ = new char[static_cast<unsigned>(width_ * height_)];
    std::memset(cells_, fill_char, static_cast<unsigned>(width_ * height_));
}

// Copy constructor: allocate a NEW block, then copy the bytes across.
// Getting this wrong (copying only the pointer) gives two objects that both
// delete[] the same memory - a double free. ASan will catch it; better to not
// write the bug in the first place.
Grid::Grid(const Grid &other)
    : width_(other.width_), height_(other.height_), cells_(nullptr) {
    const int n = width_ * height_;
    cells_ = new char[static_cast<unsigned>(n)];
    std::memcpy(cells_, other.cells_, static_cast<unsigned>(n));
}

// Copy assignment. Three things matter here:
//   1. self-assignment (g = g) must not destroy the data
//   2. the OLD block must be freed, or we leak
//   3. allocate before freeing, so a failed allocation leaves us unchanged
Grid &Grid::operator=(const Grid &other) {
    if (this == &other) return *this;

    const int n = other.width_ * other.height_;
    char *fresh = new char[static_cast<unsigned>(n)];
    std::memcpy(fresh, other.cells_, static_cast<unsigned>(n));

    delete[] cells_;

    cells_  = fresh;
    width_  = other.width_;
    height_ = other.height_;
    return *this;
}

Grid::~Grid() {
    delete[] cells_;      // delete[] because we used new[]. Never mix them.
    cells_ = nullptr;     // not required, but makes a use-after-free crash loudly
}

bool Grid::in_bounds(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

char &Grid::at(int x, int y) {
    return cells_[y * width_ + x];
}

const char &Grid::at(int x, int y) const {
    return cells_[y * width_ + x];
}

bool Grid::set(int x, int y, char value) {
    if (!in_bounds(x, y)) return false;
    at(x, y) = value;
    return true;
}

char Grid::get(int x, int y, char fallback) const {
    if (!in_bounds(x, y)) return fallback;
    return at(x, y);
}

void Grid::fill(char value) {
    std::memset(cells_, value, static_cast<unsigned>(width_ * height_));
}

std::string Grid::row(int y) const {
    if (y < 0 || y >= height_) return std::string();
    // Pointer arithmetic: cells_ + y * width_ is the address of row y.
    const char *first = cells_ + y * width_;
    return std::string(first, first + width_);
}

std::string Grid::to_string() const {
    std::string out;
    out.reserve(static_cast<unsigned>((width_ + 1) * height_));
    for (int y = 0; y < height_; ++y) {
        out += row(y);
        out += '\n';
    }
    return out;
}
