// ============================================================================
//  grid.h  -  a dynamically allocated 2-D character grid.
//
//  This is the reference example for the pointer-ownership rules of the
//  course. Read it carefully; every project you write will contain a class
//  shaped like this one.
//
//  Design notes:
//    * The cells live in ONE contiguous block of chars, not in an array of
//      pointers. Element (r, c) sits at index r * width + c. This is exactly
//      how a real image buffer or framebuffer is laid out.
//    * The class OWNS the block: it allocates in the constructor and frees in
//      the destructor. Nobody else may delete it.
//    * Because it owns a raw pointer, it must obey the Rule of Three:
//      destructor, copy constructor, copy assignment. If you write one, you
//      almost always need all three.
// ============================================================================
#ifndef COURSE_GRID_H
#define COURSE_GRID_H

#include <string>

class Grid {
public:
    // Builds a grid of the given size, every cell set to `fill`.
    // Precondition: width and height must both be positive. A caller that
    // violates this has a bug, not a recoverable runtime error, so it is
    // checked with assert() rather than an exception or a sentinel return.
    Grid(int width, int height, char fill = '.');

    // ---- Rule of Three -----------------------------------------------------
    Grid(const Grid &other);                 // deep copy
    Grid &operator=(const Grid &other);      // deep copy, self-assignment safe
    ~Grid();                                 // frees the block

    // ---- Size --------------------------------------------------------------
    int width()  const { return width_; }
    int height() const { return height_; }

    // ---- Access ------------------------------------------------------------
    // Checked access. Returns false and leaves the grid alone if (x, y) is
    // outside the grid, so callers never have to bounds-check themselves.
    bool set(int x, int y, char value);

    // Checked read. Returns `fallback` when (x, y) is outside the grid.
    char get(int x, int y, char fallback = '\0') const;

    bool in_bounds(int x, int y) const;

    // Unchecked access, for code that has already validated its indices.
    // The reference lets you write g.at(3, 4) = '#';
    char &at(int x, int y);
    const char &at(int x, int y) const;

    // Sets every cell to `value`.
    void fill(char value);

    // ---- Raw access --------------------------------------------------------
    // Hands out the underlying block so you can practise pointer arithmetic.
    // The Grid still owns the memory: do NOT delete[] what you get back, and
    // do not keep the pointer after the Grid is destroyed.
    char *data()       { return cells_; }
    const char *data() const { return cells_; }
    int         cell_count() const { return width_ * height_; }

    // ---- Rendering ---------------------------------------------------------
    // Builds a printable picture of the grid, one text line per row.
    std::string to_string() const;

    // Row `y` as a string. Empty string if y is out of range.
    std::string row(int y) const;

private:
    int   width_;
    int   height_;
    char *cells_;   // owned; width_ * height_ chars, row-major
};

#endif // COURSE_GRID_H
