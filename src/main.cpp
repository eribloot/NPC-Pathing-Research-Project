#include <iostream>
#include <vector>
#include "common/maze.hpp"

int main() {
  std::vector<std::string> maps = {
    "src/tests/test_inputs/pacman_small_simple.txt",
    "src/tests/test_inputs/pacman_full_open.txt",
    "src/tests/test_inputs/pacman_dead_ends.txt"
  };

  for (const auto& path : maps) {
    try {
        Maze m = Maze::loadFromFile(path);
        std::cout << "\nLoaded: " << path << " (" << m.n << "x" << m.n << ")"
                  << " | S=(" << m.start.x << "," << m.start.y << ")"
                  << " | D=(" << m.dest.x << "," << m.dest.y << ")\n";
          m.printRaw();
      } catch (const std::exception& e) {
        std::cerr << "Error in " << path << ": " << e.what() << '\n';
    }
  }

  return 0;
}
