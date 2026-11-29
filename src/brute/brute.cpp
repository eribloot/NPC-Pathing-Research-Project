#include "brute.hpp"

#include <vector>
#include <chrono>

void bruteHelper(
    const Maze& maze,
    Point current,
    std::vector<std::vector<bool>>& visited,
    std::vector<Point>& currentPath,
    std::vector<Point>& bestPath,
    SearchMetrics& metrics)
{
    metrics.cellsInspected++;

    if(current == maze.dest)
    {
        if(bestPath.empty() ||
           currentPath.size() < bestPath.size())
        {
            bestPath = currentPath;
        }

        return;
    }

    const int dx[4] = {0, 0, -1, 1};
    const int dy[4] = {-1, 1, 0, 0};

    for(int i = 0; i < 4; i++)
    {
        int nextX = current.x + dx[i];
        int nextY = current.y + dy[i];

        if(maze.isWalkable(nextX, nextY) &&
           !visited[nextY][nextX])
        {
            visited[nextY][nextX] = true;

            currentPath.push_back({nextX, nextY});

            bruteHelper(
                maze,
                {nextX, nextY},
                visited,
                currentPath,
                bestPath,
                metrics);

            currentPath.pop_back();

            visited[nextY][nextX] = false;
        }
    }
}



SearchMetrics runBrute(const Maze& maze)
{
    SearchMetrics metrics;
    metrics.algoName = "Brute Force";

    return metrics;
}