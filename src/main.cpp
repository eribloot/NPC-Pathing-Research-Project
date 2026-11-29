#include <iostream>
#include <iomanip>
#include <vector>
#include "common/maze.hpp"
#include "bfs/bfs.hpp"
#include "genetic/genetic.hpp"
#include "brute/brute.hpp"

int main() {
  std::vector<std::string> maps = {
    "tests/test_inputs/pacman_small_simple.txt",
    "tests/test_inputs/pacman_full_open.txt",
    "tests/test_inputs/pacman_dead_ends.txt"
  };

  for (const auto& path : maps) {
    try {
      Maze m = Maze::loadFromFile(path);
      SearchMetrics bfsRes = runBFS(m);
      SearchMetrics geneticRes = runGenetic(m);
      SearchMetrics bruteRes = runBrute(m);

      std::cout << "\n=== " << path << " (" << m.n << "x" << m.n << ") ===\n";
      std::cout << bfsRes.algoName
<< " | Found: " << (bfsRes.found ? "YES" : "NO")
<< " | Steps: " << bfsRes.pathLength
<< " | Inspected: " << bfsRes.cellsInspected
<< " | Peak Queue: " << bfsRes.peakMemUnits
<< " | Time: " << std::fixed << std::setprecision(4)
<< bfsRes.runtimeMs << " ms\n";

std::cout << geneticRes.algoName
<< " | Found: " << (geneticRes.found ? "YES" : "NO")
<< " | Steps: " << geneticRes.pathLength
<< " | Inspected: " << geneticRes.cellsInspected
<< " | Peak Memory: " << geneticRes.peakMemUnits
<< " | Time: " << std::fixed << std::setprecision(4)
<< geneticRes.runtimeMs << " ms\n";
      
      if (bfsRes.found) {
        m.printWithPath(bfsRes.path);
      }
    } catch (const std::exception& e) {
      std::cerr << "Error in " << path << ": " << e.what() << "\n";
    }
  }

  return 0;
}
