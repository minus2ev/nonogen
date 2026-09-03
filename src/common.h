#pragma once

#include <iostream>

enum class CellType {
    Unknown,
    Empty,
    Filled,
};

#define N_THREADS 8

#ifdef NONOGEN_DEBUG
    #define PROTECTED_IN_DEBUG protected
#else
    #define PROTECTED_IN_DEBUG private
#endif

inline void print_line(const std::vector<CellType>& line) {
#ifdef NONOGEN_DEBUG
    for (int x = 0; x < line.size(); x++) {
        if (line[x] == CellType::Unknown) {
            std::cerr << "?";
        } else if (line[x] == CellType::Empty) {
            std::cerr << " ";
        } else if (line[x] == CellType::Filled) {
            std::cerr << "#";
        }
    }
    std::cerr << std::endl;
#endif
}

inline void print_grid(const std::vector<std::vector<CellType>>& grid) {
#ifdef NONOGEN_DEBUG
    for (int y = 0; y < grid[0].size(); y++) {
        for (int x = 0; x < grid.size(); x++) {
            if (grid[x][y] == CellType::Unknown) {
                std::cerr << "?";
            } else if (grid[x][y] == CellType::Empty) {
                std::cerr << " ";
            } else if (grid[x][y] == CellType::Filled) {
                std::cerr << "#";
            }
        }
        std::cerr << std::endl;
    }
#endif
}
