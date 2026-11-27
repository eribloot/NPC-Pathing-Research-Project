#include "genetic.hpp"
#include <vector>


enum Move  {
    UP = 0,
    DOWN = 1,
    LEFT = 2,
    Right =3
};

struct Individual
{
    std::vector<int> genes;
    double fitness = 0.0;
};

Individual createRandomIndividual(int chromosomeLength);

SearchMetrics runGenetic(const Maze& maze)
{
    SearchMetrics metrics;
    metrics.algoName = "Genetic";
    return metrics;
}

