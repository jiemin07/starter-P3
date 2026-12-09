// ============================================================================
//  test_grid.cpp  -  worked example of how to test a class that owns memory.
//
//  Run with:   ctest --preset debug
//  or just:    ./build/debug/bin/test_grid
//
//  Note the copy tests. Those are the ones that catch a broken Rule of Three,
//  and they are the ones students most often forget to write.
// ============================================================================
#include "tiny_test.h"

#include "grid.h"

TEST(a_new_grid_reports_the_size_it_was_given) {
    Grid g(4, 3);
    CHECK_EQ(g.width(), 4);
    CHECK_EQ(g.height(), 3);
    CHECK_EQ(g.cell_count(), 12);
}

TEST(every_cell_starts_as_the_fill_character) {
    Grid g(3, 2, '*');
    for (int y = 0; y < g.height(); ++y) {
        for (int x = 0; x < g.width(); ++x) {
            CHECK_EQ(g.get(x, y), '*');
        }
    }
}

TEST(set_and_get_agree_with_each_other) {
    Grid g(5, 5);
    CHECK(g.set(2, 3, '#'));
    CHECK_EQ(g.get(2, 3), '#');
}

TEST(access_outside_the_grid_is_refused_not_crashed) {
    Grid g(3, 3);
    CHECK(!g.set(-1, 0, '#'));
    CHECK(!g.set(3, 0, '#'));
    CHECK(!g.set(0, 3, '#'));
    CHECK_EQ(g.get(99, 99, '?'), '?');
}

// A width/height of 0 or less is a programming error, not a recoverable
// condition, so the constructor asserts instead of returning a code or
// throwing. An assert failure aborts the process, so this course's
// assert-based test harness (tiny_test.h) has no way to check for it in the
// same process — there is deliberately no `a_bad_size_is_rejected` test.

TEST(rows_read_back_as_text) {
    Grid g(4, 2, '.');
    g.set(0, 0, 'A');
    g.set(3, 1, 'B');
    CHECK_STR_EQ(g.row(0), "A...");
    CHECK_STR_EQ(g.row(1), "...B");
    CHECK_STR_EQ(g.to_string(), "A...\n...B\n");
}

// --- the Rule of Three tests ------------------------------------------------

TEST(a_copied_grid_has_its_own_memory) {
    Grid original(3, 3, '.');
    Grid copy(original);          // copy constructor

    copy.set(1, 1, 'X');

    CHECK_EQ(copy.get(1, 1), 'X');
    CHECK_EQ(original.get(1, 1), '.');   // fails if the copy was shallow
    CHECK(copy.data() != original.data());
}

TEST(an_assigned_grid_has_its_own_memory) {
    Grid a(2, 2, 'a');
    Grid b(7, 4, 'b');

    b = a;                        // copy assignment; b's old block must be freed

    CHECK_EQ(b.width(), 2);
    CHECK_EQ(b.height(), 2);
    b.set(0, 0, 'Z');
    CHECK_EQ(a.get(0, 0), 'a');
    CHECK(b.data() != a.data());
}

TEST(assigning_a_grid_to_itself_is_harmless) {
    Grid g(3, 3, 'q');
    Grid &alias = g;
    g = alias;                    // must not free the block it is reading from
    CHECK_EQ(g.get(2, 2), 'q');
}

// --- pointer arithmetic -----------------------------------------------------

TEST(the_cells_are_one_contiguous_row_major_block) {
    Grid g(4, 3, '.');
    g.set(1, 2, '#');             // row 2, column 1  ->  index 2*4 + 1 = 9

    const char *p = g.data();
    CHECK_EQ(*(p + 9), '#');
    CHECK_EQ(p[9], '#');          // p[9] and *(p + 9) are the same thing
}

int main() {
    return tiny_test::run_all();
}
