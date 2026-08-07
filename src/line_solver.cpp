#include "line_solver.h"

#include <algorithm>
#include <iostream>

LineSolver::LineSolver(const std::vector<CellType>& line, const std::vector<int>& clues)
    : m_line(line), m_clues(clues) {
    m_line_reverse = m_line;
    std::reverse(m_line_reverse.begin(), m_line_reverse.end());
    m_clues_reverse = m_clues;
    std::reverse(m_clues_reverse.begin(), m_clues_reverse.end());
}

std::vector<CellType> LineSolver::solve() {
    std::vector<CellType> result(m_line.size(), CellType::Unknown);
    return result;
}

bool LineSolver::dp(int i, int j, bool reverse) {
    if (i < 0 || j < 0 || i > m_line.size() || j > m_clues.size()) {
        return false;
    }
    if (m_cache.find(std::make_tuple(i, j, reverse)) != m_cache.end()) {
        return m_cache[std::make_tuple(i, j, reverse)];
    }
    std::vector<CellType>& line = reverse ? m_line_reverse : m_line;
    std::vector<int>& clues = reverse ? m_clues_reverse : m_clues;
    // trivial cases
    if (j == 0) {
        return std::find(
            line.begin(),
            line.begin() + i,
            CellType::Filled
        ) == line.begin() + i;
    }
    if (i == 0) { // && j > 0
        return false;
    }
    // i, j - natural numbers for dp() calls; i-1, j-1 - zero-based indices
    // cell i can be empty and first j clues can fit before
    if (line[i - 1] != CellType::Filled && dp(i - 1, j, reverse)) {
        m_cache[std::make_tuple(i, j, reverse)] = true;
        return true;
    }
    // block j can end at i, and first j - 1 clues can fit before
    if (line[i - 1] != CellType::Empty) {
        bool result;
        if (j == 1) {
            // special cases for the first block as it doesn't need a leading Empty
            result = dp(i - clues[0], 0, reverse);
        } else {
            // general case
            // note: line[i - clues[j - 1] - 2] is safe because dp() would return false
            // otherwise (sanity, or i == 0 && j > 0 case) and block further evaluation
            result = dp(i - clues[j - 1] - 1, j - 1, reverse)
                && line[i - clues[j - 1] - 2] != CellType::Filled;
        }
        // check if the block actually fits
        result &= i >= clues[j - 1]
            && std::find(
                line.begin() + i - clues[j - 1],
                line.begin() + i - 1,
                CellType::Empty
            ) == line.begin() + i - 1;
        m_cache[std::make_tuple(i, j, reverse)] = result;
        return result;
    }
    // should never reach here
    return false;
}