#include <catch2/catch_test_macros.hpp>
#include "../src/line_solver.h"

class LineSolverTest : public LineSolver {
public:
    LineSolverTest(const std::vector<CellType>& line, const std::vector<int>& clues)
        : LineSolver(line, clues) {}
    bool call_dp(int i, int j, bool reverse) {
        return dp(i, j, reverse);
    }
};

TEST_CASE("DP") {
    // Standard fit with gap
    std::vector<CellType> line = {CellType::Unknown,
                                  CellType::Unknown,
                                  CellType::Empty,
                                  CellType::Unknown,
                                  CellType::Unknown,
                                  CellType::Unknown};
    std::vector<int> clues = {1, 2};
    LineSolverTest solver(line, clues);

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
}