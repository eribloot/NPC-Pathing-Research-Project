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

double calculateFitness(
    const Individual& individual,
    const Maze& maze)
{
    Point current = maze.start;

    int wallHits = 0;

    for (int gene : individual.genes)
    {
        int nextX = current.x;
        int nextY = current.y;

        switch (gene)
        {
        case UP:
            nextY--;
            break;

        case DOWN:
            nextY++;
            break;

        case LEFT:
            nextX--;
            break;

        case RIGHT:
            nextX++;
            break;
        }

        if (maze.isWalkable(nextX, nextY))
        {
            current.x = nextX;
            current.y = nextY;
        }
        else
        {
            wallHits++;
        }
    }

    int distance =
        abs(current.x - maze.dest.x) +
        abs(current.y - maze.dest.y);

    return -(distance + wallHits * 5);
}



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

Individual selectParent(
    const std::vector<Individual>& population)
{
    Individual best = population[0];

    for (const auto& individual : population)
    {
        if (individual.fitness > best.fitness)
        {
            best = individual;
        }
    }

    return best;
}

void evaluatePopulation(
    std::vector<Individual>& population,
    const Maze& maze)
{
    for (auto& individual : population)
    {
        individual.fitness =
            calculateFitness(individual, maze);
    }
}

SearchMetrics runGenetic(const Maze& maze)
{
    SearchMetrics metrics;
    metrics.algoName = "Genetic";

      auto population =
        createPopulation(10, 50);

    evaluatePopulation(population, maze);

    Individual best =
    selectParent(population);

    return metrics;
}

