#include <iostream>
#include <iomanip>
#include <vector>
#include "common/maze.hpp"
#include "bfs/bfs.hpp"
#include "genetic/genetic.hpp"

int main() {
  std::vector<std::string> maps = {
    "tests/test_inputs/pacman_small_simple.txt",
    "tests/test_inputs/pacman_full_open.txt",
    "tests/test_inputs/pacman_dead_ends.txt"
  };

  for (const auto& path : maps) {
    try {
      Maze m = Maze::loadFromFile(path);
      SearchMetrics res = runBFS(m);

      std::cout << "\n=== " << path << " (" << m.n << "x" << m.n << ") ===\n";
      std::cout << res.algoName
                << " | Found: " << (res.found ? "YES" : "NO")
                << " | Steps: " << res.pathLength
                << " | Inspected: " << res.cellsInspected
                << " | Peak Queue: " << res.peakMemUnits
                << " | Time: " << std::fixed << std::setprecision(4) << res.runtimeMs << " ms\n";
      
      if (res.found) {
        m.printWithPath(res.path);
      }
    } catch (const std::exception& e) {
      std::cerr << "Error in " << path << ": " << e.what() << "\n";
    }
  }

  return 0;
}
