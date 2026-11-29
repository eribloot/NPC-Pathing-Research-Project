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

    metrics.peakMemUnits =
    std::max(
        metrics.peakMemUnits,
        currentPath.size());

    if(!bestPath.empty() && currentPath.size() >= bestPath.size())
    {
        return;
    }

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
    auto startTime =
        std::chrono::high_resolution_clock::now();

    SearchMetrics metrics;
    metrics.algoName = "Brute Force (Pinky)";

    std::vector<std::vector<bool>> visited(
        maze.n,
        std::vector<bool>(maze.n, false));

    std::vector<Point> currentPath;
    std::vector<Point> bestPath;

    visited[maze.start.y][maze.start.x] = true;
    currentPath.push_back(maze.start);

    bruteHelper(
        maze,
        maze.start,
        visited,
        currentPath,
        bestPath,
        metrics);

    if(!bestPath.empty())
    {
        metrics.found = true;
        metrics.path = bestPath;
        metrics.pathLength =
            static_cast<int>(bestPath.size()) - 1;
    }

    auto endTime =
        std::chrono::high_resolution_clock::now();

    metrics.runtimeMs =
        std::chrono::duration<double, std::milli>(
            endTime - startTime).count();

    return metrics;
}