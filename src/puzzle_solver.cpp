#include "puzzle_solver.h"

#include "line_solver.h"

#include <numeric>

PuzzleSolver::PuzzleSolver(const std::vector<std::vector<int>>& col_clues, const std::vector<std::vector<int>>& row_clues)
    : m_row_clues(row_clues), m_col_clues(col_clues),
      m_rows(row_clues.size()), m_cols(col_clues.size()),
      m_grid(col_clues.size(), std::vector<CellType>{row_clues.size(), CellType::Unknown}) {
}

std::vector<int> PuzzleSolver::get_clues(const LineIndex& index) {
    return index.line_type == LineIndex::LineType::COL
        ? m_col_clues[index.index]
        : m_row_clues[index.index];
}

std::vector<CellType> PuzzleSolver::get_line(const LineIndex& index) {
    if (index.line_type == LineIndex::LineType::COL) {
        return m_grid[index.index];
    } else {
        std::vector<CellType> row;
        row.reserve(m_cols);
        for (int x = 0; x < m_cols; ++x) {
            row.push_back(m_grid[x][index.index]);
        }
        return row;
    }
}

bool PuzzleSolver::set_line(const LineIndex& index, const std::vector<CellType>& line) {
    for (int x = 0; x < line.size(); ++x) {
        CellType& cell =
            index.line_type == LineIndex::LineType::COL
                ? m_grid[index.index][x]
                : m_grid[x][index.index];
        if (cell == line[x]) {
            // already known value
            continue;
        } else if (cell == CellType::Unknown) {
            // insert new value
            cell = line[x];
        } else {
            // error: attemp to overwrite opposite value
            return false;
        }
    }
    return true;
}

bool PuzzleSolver::solve() {
    // rank rows and columns initially and fill the queue
    using rank_t = std::tuple<LineIndex, int>;
    std::vector<rank_t> ranking;
    for (int i = 0; i < m_cols; ++i) {
        int rank = std::accumulate(m_col_clues[i].cbegin(), m_col_clues[i].cend(), 0)
            + m_col_clues[i].size() - 1;
        ranking.push_back({{LineIndex::LineType::COL, i}, rank});
    }
    for (int i = 0; i < m_rows; ++i) {
        int rank = std::accumulate(m_row_clues[i].cbegin(), m_row_clues[i].cend(), 0)
            + m_row_clues[i].size() - 1;
        ranking.push_back({{LineIndex::LineType::ROW, i}, rank});
    }
    std::sort(ranking.begin(), ranking.end(), [](const rank_t& a, const rank_t& b) {
        return std::get<1>(a) > std::get<1>(b);
    });
    for (int i = 0; i < ranking.size(); ++i) {
        m_queue.push_back(std::get<0>(ranking[i]));
    }

    // solve loop
    for (; !m_queue.empty(); m_queue.pop_front()) {
        const auto index = m_queue.front();
        const auto line = get_line(index);
        LineSolver solver{line, get_clues(index)};
        const auto result = solver.solve();
        if (result.error) {
            // line solver error
            LineSolver::print_error(result);
            std::cerr << "Clues: ";
            for (int c : get_clues(index)) {
                std::cerr << c << " ";
            }
            std::cerr << std::endl;
            return false;
        }
        auto line_type = index.line_type == LineIndex::LineType::COL
            ? LineIndex::LineType::ROW
            : LineIndex::LineType::COL;
        for (int i = 0; i < line.size(); ++i) {
            if (line[i] != result.line[i]
                && std::find(m_queue.cbegin(), m_queue.cend(), LineIndex{line_type, i}) == m_queue.cend()) {
                m_queue.push_back({line_type, i});
            }
        }
        if (!set_line(index, result.line)) {
            // result contradiction
            std::cerr << "Result contradiction" << std::endl;
            return false;
        }
        print_grid(m_grid);
        std::cerr << std::endl;
    }

    bool solved = true;
    for (int i = 0; i < m_cols; ++i) {
        solved &= std::find(m_grid[i].cbegin(), m_grid[i].cend(), CellType::Unknown) == m_grid[i].cend();
    }
    return solved;
}