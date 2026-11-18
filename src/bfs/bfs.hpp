#pragma once
#include "../common/maze.hpp"
#include "../common/metrics.hpp"

/**
 * Solves 2D maze using Breadth-First Search (BFS).
 * Explores unvistied cells in uniform concentric distance layers
 * using a FIFO queue. Because all grid steps are uniform in cost,
 * the first time the frontier reaches maze.dest is guaranteed to
 * be the shortest possible path.
 * 
 * @param maze Validated N x N Maze instance containing s and d coordinates.
 * @return SearchMetrics struct containing optimal path and performance counters.
 */

SearchMetrics runBFS(const Maze& maze);