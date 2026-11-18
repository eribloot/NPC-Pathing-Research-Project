#include "bfs.hpp"
#include <queue>
#include <vector>
#include <algorithm>
#include <chrono>

SearchMetrics runBFS(const Maze& maze) {
  auto startTime = std::chrono::high_resolution_clock::now();

  SearchMetrics metrics;
  metrics.algoName = "BFS (Blinky)";

  int n = maze.n;
  if(n <= 0 || !maze.isWalkable(maze.start.x, maze.start.y) ||
      !maze.isWalkable(maze.dest.x, maze.dest.y)) {
        auto endTime = std::chrono::high_resolution_clock::now();
        metrics.runtimeMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
        return metrics;
    }
  
  // Track visited coords to prevent cycles and redundant frontier pushes
  std::vector<std::vector<bool>> visited(n, std::vector<bool>(n, false));

  // Store parent ponters so we can backtrack from D to S once reached
  std::vector<std::vector<Point>> parent(n, std::vector<Point>(n, {-1, -1}));

  // FIFO drives concentric layer-by-layer expansion
  std::queue<Point> frontier;
  frontier.push(maze.start);
  visited[maze.start.y][maze.start.x] = true;
  metrics.peakMemUnits = 1;

  // 4 - directional cardinal movement: Up, Down, Left, Right
  const int dx[4] = {0, 0, -1, 1};
  const int dy[4] = {-1, 1, 0, 0};

  while(!frontier.empty()) {
    // record peak frontier queue size as space complexity metric
    metrics.peakMemUnits = std::max(metrics.peakMemUnits, frontier.size());

    Point curr = frontier.front();
    frontier.pop();
    metrics.cellsInspected++;

    // Stop immediately upon reaching Pac-Man
    if(curr == maze.dest) {
      metrics.found = true;
      break;
    }

    // Expand all valid unvisited adjacent tiles at distance k + 1
    for(int i = 0; i < 4; i++) {
      int nextX = curr.x + dx[i];
      int nextY = curr.y + dy[i];

      if(maze.isWalkable(nextX, nextY) && !visited[nextY][nextX]) {
        visited[nextY][nextX] = true;
        parent[nextY][nextX] = curr;
        frontier.push({nextX, nextY});
      }
    }
  }

  // reconstructed ordered path P = {S, c1, c2, ..., D} if destination was reached
  if(metrics.found) {
    Point step = maze.dest;
    while(step != maze.start) {
      metrics.path.push_back(step);
      step = parent[step.y][step.x];
    }
    metrics.path.push_back(maze.start);

    std::reverse(metrics.path.begin(), metrics.path.end());
    metrics.pathLength = static_cast<int>(metrics.path.size()) - 1;
  }

  auto endTime = std::chrono::high_resolution_clock::now();
  metrics.runtimeMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();

  return metrics;

}