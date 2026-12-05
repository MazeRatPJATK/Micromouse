#pragma once
#include <cstdint>
#include "../Map.hpp"
#include <functional>
#include "../../util/Util.hpp"
#include <bits/stdc++.h>
#include "../../globals.hpp"

#define ROW 13
#define COL 13

// Creating a shortcut for int, int pair type
using Pair = std::pair<int, int>;

// Creating a shortcut for pair<int, pair<int, int>> type
using two_pair = std::pair<double, std::pair<int, int>>;

// A structure to hold the necessary parameters
struct cell {
    // Row and Column index of its parent
    // Note that the range of i is [0 to ROW-1] and the range of j is [0 to COL-1]
    int parent_i, parent_j;

    // f = g + h
    double f, g, h;
};

class a_star {
private:
    bool isValid(int row, int col);
    bool isUnBlocked(const std::array<std::array<Tile, ROW>, COL> &maze, int origin_row, int origin_column, int target_row, int target_column);
    bool isDestination(int row, int col, Pair dest);
    double calculateHeuristicValue(int row, int col, Pair dest);
    void tracePath(cell cellDetails[][COL], Pair dest);
    void aStarSearch(const std::array<std::array<Tile, ROW>, COL> &maze, Pair src, Pair dest);

public:
    void step();
};