#pragma once
#include <string>
#include <vector>
#include <cstddef>
#include "maze.cpp"

/**
 * Eval metrics returned by every pathfinding algo
 * - Path Length
 * - Time Complexity
 * - Space Complexity
 * - Total Cells inspected during execution
 */

struct SearchMetrics {
  std::string algoName;          // ex. "BFS Blinky"
  std::vector<Point> path;       // ordered sequence 
  int pathLength = 0;            // total steps taken
  long long cellsInspected = 0;  // Number of cells evaluated
  size_t peakMemUnits = 0;       // Max FIFO queue size, recursion depth, or pop size
  double runtimeMs = 0.0;        // Wall-clock execution time in ms
  bool found = false;            // True if Valid Route from S to D found
  bool timedOut = false;         // True if terminated early due 
};