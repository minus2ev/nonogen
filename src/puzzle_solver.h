#pragma once

#include <vector>
#include <deque>
#include <mutex>
#include <thread>

#include "common.h"
#include "blocking_queue.h"
#include "line_solver.h"

struct LineIndex {
    enum class LineType {
        COL,
        ROW
    } line_type;
    int index;

    bool operator==(const LineIndex& rhs) const { return line_type == rhs.line_type && index == rhs.index; }
};

struct LineResult {
    LineIndex index;
    SolveResult result;
};

class PuzzleSolver {
public:
    PuzzleSolver(const std::vector<std::vector<int>>& col_clues, const std::vector<std::vector<int>>& row_clues);
    std::vector<std::vector<CellType>> get_grid() { return m_grid; }
    bool solve();

private:
    std::vector<int> get_clues(const LineIndex& index);
    std::vector<CellType> get_line(const LineIndex& index);
    bool set_line(const LineIndex& index, const std::vector<CellType>& line);

    int m_rows, m_cols;
    std::vector<std::vector<int>> m_row_clues;
    std::vector<std::vector<int>> m_col_clues;
    std::vector<std::vector<CellType>> m_grid;

    std::mutex m_grid_mutex;
    BlockingQueue<LineIndex> m_task_queue;
    BlockingQueue<LineResult> m_result_queue;
    std::vector<std::thread> m_workers;
};