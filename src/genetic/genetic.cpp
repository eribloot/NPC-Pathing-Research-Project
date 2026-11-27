#include "genetic.hpp"
#include <vector>
#include <random>

enum Move  {
    UP = 0,
    DOWN = 1,
    LEFT = 2,
    RIGHT =3
};



struct Individual
{
    std::vector<int> genes;
    double fitness = 0.0;
};

Individual createRandomIndividual(int chromosomeLength)
{
    Individual individual;

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<int> moveDist(0, 3);

    for (int i = 0; i < chromosomeLength; i++)
    {
        individual.genes.push_back(moveDist(gen));
    }

    return individual;
}

std::vector<Individual> createPopulation(
    int populationSize,
    int chromosomeLength)
{
    std::vector<Individual> population;

    for (int i = 0; i < populationSize; i++)
    {
        population.push_back(
            createRandomIndividual(chromosomeLength)
        );
    }

    return population;
}

SearchMetrics runGenetic(const Maze& maze)
{
    SearchMetrics metrics;
    metrics.algoName = "Genetic";
    return metrics;
}

