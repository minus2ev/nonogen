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

SolveResult LineSolver::solve() {
    std::vector<CellType> line{m_line};
    for (int i = 0; i < m_line.size(); ++i) {
        bool empty = can_be_empty(i);
        bool filled = can_be_filled(i);
        if (empty && !filled) {
            line[i] = CellType::Empty;
        } else if (!empty && filled) {
            line[i] = CellType::Filled;
        } else if (!empty && !filled) {
            return {line, true, i};
        }
    }
    return {line, false, -1};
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
    // note: i, j - natural numbers for dp() calls; i-1, j-1 - zero-based indices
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
                && line[i - clues[j - 1] - 1] != CellType::Filled;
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

bool LineSolver::can_be_empty(int i) {
    if (i < 0 || i >= m_line.size() || m_line[i] == CellType::Filled) {
        return false;
    }
    for (int j = 0; j <= m_clues.size(); ++j) {
        if (dp(i, j, false) && dp(m_line.size() - i - 1, m_clues.size() - j, true)) {
            return true;
        }
    }
    return false;
}

bool LineSolver::can_be_filled(int i) {
    if (i < 0 || i >= m_line.size() || m_line[i] == CellType::Empty) {
        return false;
    }
    for (int j = 0; j < m_clues.size(); ++j) {
        // find leftmost and rightmost starting positions of valid block j
        // placement covering i
        int left = -1, right = -1;
        for (int pos = i - m_clues[j] + 1; pos <= i; ++pos) {
            if (pos < 0 || pos + m_clues[j] > m_line.size()) {
                continue;
            }
            if (std::find(
                    m_line.begin() + pos,
                    m_line.begin() + pos + m_clues[j],
                    CellType::Empty)
                == m_line.begin() + pos + m_clues[j]) {
                if (pos > 0 && m_line[pos - 1] == CellType::Filled) {
                    // Filled cell to the left of possible block position
                    continue;
                }
                if (pos < m_line.size() - m_clues[j] && m_line[pos + m_clues[j]] == CellType::Filled) {
                    // Filled cell to the right of possible block position
                    continue;
                }
                if (left == -1) {
                    left = right = pos;
                } else {
                    right = pos;
                }
            }
        }
        if (left == -1 || right == -1) {
            // clue j cannot fit over cell i
            continue;
        }
        for (int pos = left; pos <= right; ++pos) {
            bool left_fit, right_fit;
            if (j == 0) {
                // special case for the first block
                left_fit = dp(pos, 0, false);
            } else {
                left_fit = dp(pos - 1, j, false);
            }
            if (j == m_clues.size() - 1) {
                // special case for the last block
                right_fit = dp(m_line.size() - pos - m_clues[j], 0, true);
            } else {
                right_fit = dp(m_line.size() - pos - m_clues[j] - 1, m_clues.size() - j - 1, true);
            }
            if (left_fit && right_fit) {
                return true;
            }
        }
    }
    return false;
}

void LineSolver::print_error(const SolveResult& res) {
    if (!res.error) {
        std::cerr << "No error." << std::endl;
    } else {
        std::cerr << "Error at position " << res.error_index << ", line:" << std::endl;
        print_line(res.line);
    }
}