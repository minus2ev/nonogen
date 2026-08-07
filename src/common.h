#pragma once

#ifdef NONOGEN_DEBUG
    #define PROTECTED_IN_DEBUG protected
#else
    #define PROTECTED_IN_DEBUG private
#endif

enum class CellType {
    Unknown,
    Empty,
    Filled,
};