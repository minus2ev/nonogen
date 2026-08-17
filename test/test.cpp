#include <catch2/catch_test_macros.hpp>
#include "../src/line_solver.h"
#include "../src/puzzle_solver.h"

// #include <iostream>

class LineSolverTest : public LineSolver {
public:
    LineSolverTest(const std::vector<CellType>& line, const std::vector<int>& clues)
        : LineSolver(line, clues) {}
    bool call_dp(int i, int j, bool reverse) {
        return dp(i, j, reverse);
    }
    bool call_can_be_empty(int i) {
        return can_be_empty(i);
    }
    bool call_can_be_filled(int i) {
        return can_be_filled(i);
    }
};

TEST_CASE("DP") {
    std::vector<CellType> line;
    std::vector<int> clues;
    LineSolverTest solver({}, {});

    // Standard fit with gap
    line = {CellType::Unknown,
            CellType::Unknown,
            CellType::Empty,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown};
    clues = {1, 2};
    solver = LineSolverTest{line, clues};

    REQUIRE(solver.call_dp(6, 2, false) == true);
    REQUIRE(solver.call_dp(4, 2, false) == false);
    REQUIRE(solver.call_dp(3, 1, false) == true);
    REQUIRE(solver.call_dp(6, 2, true) == true);
    REQUIRE(solver.call_dp(3, 2, true) == false);

    // exact fit
    line = {CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown};
    clues = {2, 2};
    solver = LineSolverTest{line, clues};

    REQUIRE(solver.call_dp(5, 2, false) == true);
    REQUIRE(solver.call_dp(4, 2, false) == false);
    REQUIRE(solver.call_dp(2, 1, false) == true);
    REQUIRE(solver.call_dp(3, 1, false) == true);

    // forced Filled cell interruption
    line = {CellType::Unknown,
            CellType::Filled,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown};
    clues = {1};
    solver = LineSolverTest{line, clues};

    REQUIRE(solver.call_dp(0, 0, false) == true);
    REQUIRE(solver.call_dp(1, 0, false) == true);
    REQUIRE(solver.call_dp(2, 0, false) == false);
    REQUIRE(solver.call_dp(5, 0, false) == false);
    REQUIRE(solver.call_dp(2, 1, false) == true);

    // forced Empty cell blockage
    line = {CellType::Filled,
            CellType::Empty,
            CellType::Filled};
    clues = {2};
    solver = LineSolverTest{line, clues};

    REQUIRE(solver.call_dp(3, 1, false) == false);
    REQUIRE(solver.call_dp(2, 1, false) == false);

    // impossible line
    line = {CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown};
    clues = {2, 3};
    solver = LineSolverTest{line, clues};

    REQUIRE(solver.call_dp(4, 2, false) == false);
    REQUIRE(solver.call_dp(4, 2, true) == false);

    // Empty line, no clues
    line = {CellType::Empty,
            CellType::Empty,
            CellType::Empty};
    clues = {};
    solver = LineSolverTest{line, clues};

    REQUIRE(solver.call_dp(3, 0, false) == true);
    REQUIRE(solver.call_dp(0, 0, false) == true);

    // single Filled block at boundary
    line = {CellType::Filled,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown};
    clues = {2};
    solver = LineSolverTest{line, clues};

    REQUIRE(solver.call_dp(1, 1, false) == false);
    REQUIRE(solver.call_dp(1, 0, false) == false);

    // multi-block squeeze
    line = {CellType::Unknown,
            CellType::Empty,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown};
    clues = {2, 2};
    solver = LineSolverTest{line, clues};

    REQUIRE(solver.call_dp(6, 2, false) == false);

    // Filled cell, no clues
    line = {CellType::Empty,
            CellType::Empty,
            CellType::Filled,
            CellType::Empty};
    clues = {};
    solver = LineSolverTest{line, clues};

    REQUIRE(solver.call_dp(4, 0, false) == false);

    // oversized clue
    line = {CellType::Unknown,
            CellType::Unknown};
    clues = {5};
    solver = LineSolverTest{line, clues};

    REQUIRE(solver.call_dp(2, 1, false) == false);
};

TEST_CASE("EmptyAndFilled") {
    std::vector<CellType> line;
    std::vector<int> clues;
    LineSolverTest solver({}, {});
    std::vector<bool> expectedEmpty, expectedFilled;

    line = {CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown};
    clues = {4};
    solver = LineSolverTest{line, clues};

    expectedEmpty = {true, false, false, false, true};
    expectedFilled = {true, true, true, true, true};
    for (int i = 0; i < line.size(); ++i) {
        REQUIRE(solver.call_can_be_empty(i) == expectedEmpty[i]);
        REQUIRE(solver.call_can_be_filled(i) == expectedFilled[i]);
    }

    line = {CellType::Filled,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Filled};
    clues = {1, 1};
    solver = LineSolverTest{line, clues};

    expectedEmpty = {false, true, true, true, false};
    expectedFilled = {true, false, false, false, true};
    for (int i = 0; i < line.size(); ++i) {
        REQUIRE(solver.call_can_be_empty(i) == expectedEmpty[i]);
        REQUIRE(solver.call_can_be_filled(i) == expectedFilled[i]);
    }

    line = {CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown};
    clues = {3, 3};
    solver = LineSolverTest{line, clues};

    expectedEmpty = {false, false, false, true, false, false, false};
    expectedFilled = {true, true, true, false, true, true, true};
    for (int i = 0; i < line.size(); ++i) {
        REQUIRE(solver.call_can_be_empty(i) == expectedEmpty[i]);
        REQUIRE(solver.call_can_be_filled(i) == expectedFilled[i]);
    }

    line = {CellType::Unknown,
            CellType::Empty,
            CellType::Filled,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Empty};
    clues = {3};
    solver = LineSolverTest{line, clues};

    expectedEmpty = {true, true, false, false, false, true};
    expectedFilled = {false, false, true, true, true, false};
    for (int i = 0; i < line.size(); ++i) {
        REQUIRE(solver.call_can_be_empty(i) == expectedEmpty[i]);
        REQUIRE(solver.call_can_be_filled(i) == expectedFilled[i]);
    }

    line = {CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Filled,
            CellType::Unknown,
            CellType::Unknown};
    clues = {2};
    solver = LineSolverTest{line, clues};

    expectedEmpty = {true, true, true, true, false, true, true};
    expectedFilled = {false, false, false, true, true, true, false};
    for (int i = 0; i < line.size(); ++i) {
        REQUIRE(solver.call_can_be_empty(i) == expectedEmpty[i]);
        REQUIRE(solver.call_can_be_filled(i) == expectedFilled[i]);
    }

    line = {CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown};
    clues = {};
    solver = LineSolverTest{line, clues};

    expectedEmpty = {true, true, true, true};
    expectedFilled = {false, false, false, false};
    for (int i = 0; i < line.size(); ++i) {
        REQUIRE(solver.call_can_be_empty(i) == expectedEmpty[i]);
        REQUIRE(solver.call_can_be_filled(i) == expectedFilled[i]);
    }

    line = {CellType::Filled,
            CellType::Filled,
            CellType::Filled};
    clues = {1};
    solver = LineSolverTest{line, clues};

    expectedEmpty = {false, false, false};
    expectedFilled = {false, false, false};
    for (int i = 0; i < line.size(); ++i) {
        REQUIRE(solver.call_can_be_empty(i) == expectedEmpty[i]);
        REQUIRE(solver.call_can_be_filled(i) == expectedFilled[i]);
    }

    line = {CellType::Unknown,
            CellType::Unknown,
            CellType::Empty,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown};
    clues = {2, 3};
    solver = LineSolverTest{line, clues};

    expectedEmpty = {false, false, true, false, false, false};
    expectedFilled = {true, true, false, true, true, true};
    for (int i = 0; i < line.size(); ++i) {
        REQUIRE(solver.call_can_be_empty(i) == expectedEmpty[i]);
        REQUIRE(solver.call_can_be_filled(i) == expectedFilled[i]);
    }
};

TEST_CASE("RealLineSolver") {
    std::vector<CellType> line;
    std::vector<int> clues;
    LineSolverTest solver({}, {});
    std::vector<bool> expectedEmpty, expectedFilled;

    // discovered on real puzzle solve try
    line = {CellType::Unknown,
            CellType::Unknown,
            CellType::Filled,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Unknown,
            CellType::Filled};
    clues = {1, 1, 1, 2, 1, 1};
    solver = LineSolverTest{line, clues};

    expectedEmpty = {false, true, false, true, false, true, false, false, true, false, true, false};
    expectedFilled = {true, false, true, false, true, false, true, true, false, true, false, true};
    for (int i = 0; i < line.size(); ++i) {
        REQUIRE(solver.call_can_be_empty(i) == expectedEmpty[i]);
        REQUIRE(solver.call_can_be_filled(i) == expectedFilled[i]);
    }
};

TEST_CASE("FullPuzzleSolve") {
    // https://www.nonograms.org/nonograms/i/81369
    std::vector<std::vector<int>> col_clues{
        {5, 1},
        {2, 2, 1},
        {1, 4, 1, 1},
        {1, 2, 1, 1, 1},
        {1, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1},
        {1, 1, 1, 2, 1, 1},
        {1, 1, 2, 2, 1},
        {1, 2, 2, 1},
        {1, 6, 1},
        {2, 1, 1},
        {6, 1},
        {1, 1},
        {1, 2, 1},
        {5, 1},
        {1, 2},
        {5, 1},
        {1, 3}
    };
    std::vector<std::vector<int>> row_clues{
        {6},
        {2, 2},
        {1, 6, 2, 2, 2},
        {1, 2, 2, 1, 1, 1},
        {1, 1, 2, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 2, 1, 1, 5},
        {1, 4, 6, 1},
        {1, 3, 2},
        {7, 1},
        {1, 2},
        {13}
    };
    PuzzleSolver solver{col_clues, row_clues};
    REQUIRE(solver.solve());
    std::vector<std::vector<int>> expected_raw{
        {0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 1, 0},
        {0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 1},
        {0, 1, 0, 1, 1, 1, 1, 0, 0, 1, 0, 1},
        {1, 0, 1, 1, 0, 0, 0, 1, 0, 1, 0, 1},
        {1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1},
        {1, 0, 1, 0, 1, 0, 1, 1, 0, 1, 0, 1},
        {1, 0, 1, 0, 0, 1, 1, 0, 1, 1, 0, 1},
        {1, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 1},
        {0, 1, 0, 1, 1, 1, 1, 1, 1, 0, 0, 1},
        {0, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1},
        {0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
        {0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 1},
        {0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 1, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 0},
        {0, 0, 1, 1, 1, 1, 1, 0, 1, 0, 0, 0},
        {0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0}
    };
    const auto grid = solver.get_grid();
    for (int x = 0; x < grid.size(); ++x) {
        for (int y = 0; y < grid[0].size(); ++y) {
            REQUIRE(((grid[x][y] == CellType::Empty && expected_raw[x][y] == 0) || (grid[x][y] == CellType::Filled && expected_raw[x][y] == 1)));
        }
    }

    // ToDo: https://www.nonograms.org/nonograms/i/33101
};