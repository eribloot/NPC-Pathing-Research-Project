#include "brute.hpp"

#include <vector>
#include <chrono>

void bruteHelper(
    const Maze& maze,
    Point current,
    std::vector<std::vector<bool>>& visited,
    std::vector<Point>& currentPath,
    std::vector<Point>& bestPath,
    SearchMetrics& metrics);

SearchMetrics runBrute(const Maze& maze)
{
    SearchMetrics metrics;
    metrics.algoName = "Brute Force";

    return metrics;
}