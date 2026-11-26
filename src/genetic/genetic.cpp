#include "genetic.hpp"
#include <vector>

struct Individual
{
    std::vector<int> genes;
    double fitness;
};

SearchMetrics runGenetic(const Maze& maze)
{
    SearchMetrics metrics;
    metrics.algoName = "Genetic";
    return metrics;
}

