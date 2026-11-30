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
      SearchMetrics bruteRes = runBrute(m);
      SearchMetrics geneticRes = runGenetic(m);
      

      std::cout << "\n=== " << path << " (" << m.n << "x" << m.n << ") ===\n";
      std::cout << bfsRes.algoName
<< " | Found: " << (bfsRes.found ? "YES" : "NO")
<< " | Steps (Most optimal path): " << bfsRes.pathLength
<< " | Cells inspected: " << bfsRes.cellsInspected
<< " | Most Queue States: " << bfsRes.peakMemUnits
<< " | Time: " << std::fixed << std::setprecision(4)
<< bfsRes.runtimeMs << " ms\n";

std::cout << bruteRes.algoName
<< " | Found: " << (bruteRes.found ? "YES" : "NO")
<< " | Steps (Most optimal path): " << bruteRes.pathLength
<< " | Total Cells inspected : " << bruteRes.cellsInspected
<< " | Most stack Frames: " << bruteRes.peakMemUnits
<< " | Time: " << std::fixed << std::setprecision(4)
<< bruteRes.runtimeMs << " ms\n";

std::cout << geneticRes.algoName
<< " | Found: " << (geneticRes.found ? "YES" : "NO")
<< " | Steps (Most optimal path): " << geneticRes.pathLength
<< " | Total Genetic Evals.: " << geneticRes.cellsInspected
<< " | Candidate Evals. Every Generation: " << geneticRes.peakMemUnits
<< " | Time: " << std::fixed << std::setprecision(4)
<< geneticRes.runtimeMs << " ms\n";
      


      if (bfsRes.found)
{
    std::cout << "\nBFS Path:\n";
    m.printWithPath(bfsRes.path);
}

if (bruteRes.found)
{
    std::cout << "\nBrute Force Path:\n";
    m.printWithPath(bruteRes.path);
}

std::cout << "\nGenetic Path:\n";

m.printWithPath(geneticRes.path);

    } catch (const std::exception& e) {
      std::cerr << "Error in " << path << ": " << e.what() << "\n";
    }
  }

  return 0;
}
