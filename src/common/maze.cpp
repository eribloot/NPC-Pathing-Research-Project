#include "maze.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

Maze Maze::loadFromFile(const std::string& filepath) {
  std::ifstream file(filepath);
  // error handling: file not found
  if(!file.is_open()) {
    throw std::runtime_error("Failed to open maze file: " + filepath);
  }
  // Read grid dimension N from first line
  Maze m;
  // error handling: if dimension is missing
  if (!(file >> m.n) || m.n <= 0) {
    throw std::runtime_error("Invalid or missing grid dimension N in " + filepath);
  }

  // Initialize N x N matrix pre-filled with walls (1)
  m.grid.assign(m.n, std::vector<int>(m.n, 1));
  bool hasStart = false;
  bool hasDest = false;

  // Parse row by row (y = vertical row index, x = horizontal column index.)
  for (int y = 0; y < m.n; ++y) {
    std::string row;
    //error handling: if row size doesnt match dimension input
    if(!(file >> row)) {
      throw std::runtime_error("Unexpected end of file at row " + std::to_string(y));
    }

    // error handling: Enforce strict N x N geometry
    if(static_cast<int>(row.size()) != m.n) {
      throw std::runtime_error("Row " + std::to_string(y) + " length (" +
                              std::to_string(row.size()) + ") does not match N=" +
                              std::to_string(m.n));
    }

    for (int x = 0; x < m.n; x++) {
      char c = row[x];

      if(c == '#') {
        // Impassible wall
        m.grid[y][x] = 1;
      } else if (c == '.' || c == 'S' || c == 'D') {
        // all non walls are traversible (0)
        m.grid[y][x] = 0;

        // check if start and destination exists
        if (c == 'S') {
          m.start = {x,y};
          hasStart = true;
        } else if (c == 'D') {
          m.dest = {x, y};
          hasDest = true;
        }
      } else {
        // Error handling: catch typos or stray chars
        throw std::runtime_error(std::string("Invalid character '") + c +
                                "' at (" + std::to_string(x) + ", " + std::to_string(y) + ")");
      }
    }
  }

  // Error handling: make sure map has both start and end
  if(!hasStart || !hasDest) {
    throw std::runtime_error("Maze file must contain both 'S' and 'D'.");
  }

  return m;
}

bool Maze::inBounds(int x, int y) const {
  return x >= 0 && x < n && y >= 0 && y < n;
}

bool Maze::isWalkable(int x, int y) const {
  // runs through inBounds first so grid[y][x] never accesses out-of-range memory
  return inBounds(x, y) && grid[y][x] == 0;
}

void Maze::printRaw() const {
  // reuse printWithPath with an empty path to avoid duping logic
  printWithPath({});
}

void Maze::printWithPath(const std::vector<Point>& path) const {
  // reconstruct ASCII map from bin grid
  std::vector<std::string> canvas(n, std::string(n, ' '));
  for(int y = 0; y < n; y++) {
    for(int x = 0; x < n; x++) {
      canvas[y][x] = (grid[y][x] == 1) ? '#' : '.';
    }
  }

  // Overlay breadcrumbs ('*') for every coordinate along returned sol path
  for (const auto& p: path) {
    if(inBounds(p.x, p.y)) {
      canvas[p.y][p.x] = '*';
    }
  }

  // Re-pin start and dest markers, so breadcrumbs don't overwrite them
  canvas[start.y][start.x] = 'S';
  canvas[dest.y][dest.x] = 'D';

  for (const auto& line : canvas) {
    std::cout << line << '\n';
  }
}