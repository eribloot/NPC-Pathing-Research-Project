#pragma once
#include <vector>
#include <string>

/**
 * Represents a 2D Grid coordinate within N x N maze enviornment.
 * Note for indexing:
 *    x = col index (horizontal, left-to-right: 0 to N-1)
 *    y = row index (vertical, top-to-bottom:   0 to N-1)
 */
struct Point {
    int x = -1;
    int y = -1;
    
    bool operator==(const Point& other) const {return x == other.x && y == other.y; }
    bool operator!=(const Point& other) const {return !(*this == other); }
};

/**
 * Encapsulates the 2D N x N grid environment for NPC pathfinding benchmarks.
 * Converts human-readable ASCII map files into a bin matrix M where:
 *    0 = traversible corridor / open space
 *    1 = impassible wall / obstacle
 */
class Maze {
  public:
    int n = 0;                            // Dimension of the N x N square grid
    std::vector<std::vector<int>> grid;   // Access as grid[y][x] (row y, col x)
    Point start;                          // Default Ghost starting coordinate S(x1, y1)
    Point dest;                           // Target Pac-Man destination coordinate D(x2, y2)

    /**
     * Parses maze file from disk and validates formatting.
     * Expected structure:
     *  Line 1: Integer N (grid width and height)
     *  Line 2...N+1: N characters per row ('#', '.', 'S', or 'D')
     * 
     * @param filepath Relative or absolute path to the .txt maze file
     * @return populated validated Maze instance
     * @throws std::runtime_error if file cannot be opened, dimensions mismatch,
     *         invalid characters exist, or, 'S'/'D' markers are missing.
     */
    static Maze loadFromFile(const std::string& filepath);

    /**
     * Checks whether given (x,y) coord falls inside [0, N-1] grid bounds
     */
    bool inBounds(int x, int y) const;

    /**
     * Check whether given (x,y) coord is both inside boundaries
     * AND open terrain (grind[y][x] == 0). Use for algo neighbor
     * checks to avoid OOB memory acces or wall collisions.
     */
    bool isWalkable(int x, int y) const;

    /**
     * Prints unmodified ASCII maze layout. Duh.
     */
    void printRaw() const;

    /**
     * Prints ASCII maze with a solution path overlaid.
     * Path coordinates are drawn as '*', while 'S' and 'D' remain pinned.
     * 
     * @param path Ordered sequence of points P = {S, c1, c2, ..., D} returned by solver. 
     */
    void printWithPath(const std::vector<Point>& path) const;
};