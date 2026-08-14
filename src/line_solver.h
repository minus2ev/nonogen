#pragma once

#include <vector>
#include <tuple>
#include <map>

#include "common.h"

struct SolveResult {
    std::vector<CellType> line;
    bool error;
    int error_index;
};

class LineSolver {
public:
    LineSolver(const std::vector<CellType>& line, const std::vector<int>& clues);
    SolveResult solve();
    static void print_error(const SolveResult& res);

PROTECTED_IN_DEBUG:
    // dp() calculates (or fetches from cache) if the first i cells can be filled
    // with the first j clues, in reverse order if requested
    bool dp(int i, int j, bool reverse);
    bool can_be_empty(int i);
    bool can_be_filled(int i);

private:
    std::vector<CellType> m_line, m_line_reverse;
    std::vector<int> m_clues, m_clues_reverse;
    std::map<std::tuple<int /* i */, int /* j */, bool /* reverse */>, bool> m_cache{};
};