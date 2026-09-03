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
    std::lock_guard<std::mutex> lock(m_grid_mutex);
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
    std::lock_guard<std::mutex> lock(m_grid_mutex);
    for (int x = 0; x < line.size(); ++x) {
        CellType& cell =
            index.line_type == LineIndex::LineType::COL
                ? m_grid[index.index][x]
                : m_grid[x][index.index];
        if (cell == line[x] || line[x] == CellType::Unknown) {
            // already known value or unknown in partial deduction, do nothing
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
        m_task_queue.push(std::get<0>(ranking[i]));
    }
    int pending_tasks = ranking.size();

    for (int n = 0; n < N_THREADS; ++n) {
        m_workers.emplace_back([this] {
            while (auto task = m_task_queue.pop()) {
                const auto line = get_line(*task);
                const auto clues = get_clues(*task);
                LineSolver solver{line, clues};
                m_result_queue.push({*task, solver.solve()});
            }
        });
    }

    bool solve_result = true;
    // solve loop
    while (pending_tasks > 0) {
        auto result = m_result_queue.pop().value();
        --pending_tasks;

        if (result.result.error) {
            // line solver error
            LineSolver::print_error(result.result);
            std::cerr << "Clues: ";
            for (int c : get_clues(result.index)) {
                std::cerr << c << " ";
            }
            std::cerr << std::endl;
            solve_result = false;
            break;
        }
        // schedule perpendicular lines for re-evaluation if they have changed
        auto line_type = result.index.line_type == LineIndex::LineType::COL
            ? LineIndex::LineType::ROW
            : LineIndex::LineType::COL;
        const auto orig_line = get_line(result.index);
        if (!set_line(result.index, result.result.line)) {
            // result contradiction
            std::cerr << "Result contradiction" << std::endl;
            solve_result = false;
            break;
        }
        for (int i = 0; i < result.result.line.size(); ++i) {
            if (orig_line[i] != result.result.line[i]) {

                if (m_task_queue.push_unique({line_type, i})) {
                    ++pending_tasks;
                }
            }
        }
        print_grid(m_grid);
        std::cerr << std::endl;
    }

    m_task_queue.terminate();
    m_result_queue.terminate();
    for (auto& worker : m_workers) {
        worker.join();
    }

    for (int i = 0; i < m_cols; ++i) {
        solve_result &= std::find(m_grid[i].cbegin(), m_grid[i].cend(), CellType::Unknown) == m_grid[i].cend();
    }
    return solve_result;
}