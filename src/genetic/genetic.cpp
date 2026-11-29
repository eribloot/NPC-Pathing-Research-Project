#include "genetic.hpp"
#include <vector>
#include <random>
#include <chrono>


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

        if(current == maze.dest)
    {
        return 1000000.0;
    }
}
        else
        {
            wallHits++;
        }
    }

    int distance =
 abs(current.x - maze.dest.x) +
 abs(current.y - maze.dest.y);

if(current == maze.dest)
{
    return 1000000.0;
}

return -(distance * 20 + wallHits * 3);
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
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<int>
        dist(0, population.size() - 1);

    Individual best =
        population[dist(gen)];

    for(int i = 0; i < 4; i++)
    {
        Individual challenger =
            population[dist(gen)];

        if(challenger.fitness > best.fitness)
        {
            best = challenger;
        }
    }

    return best;
}

Individual crossover(
    const Individual& parent1,
    const Individual& parent2)
{
    Individual child;

    int midpoint =
        parent1.genes.size() / 2;

    for (int i = 0; i < midpoint; i++)
    {
        child.genes.push_back(
            parent1.genes[i]
        );
    }

    for (size_t i = midpoint;
         i < parent2.genes.size();
         i++)
    {
        child.genes.push_back(
            parent2.genes[i]
        );
    }

    return child;
}

void mutate(Individual& individual, double mutationRate)
{
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_real_distribution<double>
        chance(0.0, 1.0);

    std::uniform_int_distribution<int>
        moveDist(0, 3);

    for (auto& gene : individual.genes)
    {
        if (chance(gen) < mutationRate)
        {
            gene = moveDist(gen);
        }
    }
}

Point simulateIndividual(
    const Individual& individual,
    const Maze& maze)
{
    Point current = maze.start;

    for (int gene : individual.genes)
    {
        int nextX = current.x;
        int nextY = current.y;

        switch (gene)
        {
        case UP:    nextY--; break;
        case DOWN:  nextY++; break;
        case LEFT:  nextX--; break;
        case RIGHT: nextX++; break;
        }

        if (maze.isWalkable(nextX, nextY))
    {
        current.x = nextX;
        current.y = nextY;

        if(current == maze.dest)
    {
        return current;
    }
}
    }

    return current;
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

std::vector<Point> buildPath(
    const Individual& individual,
    const Maze& maze)
{
    std::vector<Point> path;

    Point current = maze.start;
    path.push_back(current);

    for (int gene : individual.genes)
    {
        int nextX = current.x;
        int nextY = current.y;

        switch (gene)
        {
        case UP:    nextY--; break;
        case DOWN:  nextY++; break;
        case LEFT:  nextX--; break;
        case RIGHT: nextX++; break;
        }

        if (maze.isWalkable(nextX, nextY))
        {
            current.x = nextX;
            current.y = nextY;

            path.push_back(current);

            if (current == maze.dest)
            {
                break;
            }
        }
    }

    return path;
}

SearchMetrics runGenetic(const Maze& maze)
{
    auto startTime =
    std::chrono::high_resolution_clock::now();

    SearchMetrics metrics;
    metrics.algoName = "Genetic (Inky)";

    constexpr int POPULATION_SIZE = 1000;
    constexpr int CHROMOSOME_LENGTH = 150;
    constexpr int GENERATIONS = 2000;

    auto population =
        createPopulation(
            POPULATION_SIZE,
            CHROMOSOME_LENGTH
        );

    for (int generation = 0;
         generation < GENERATIONS;
         generation++)
    {
        evaluatePopulation(population, maze);

        std::vector<Individual> newPopulation;

        Individual elite =
            selectParent(population);
            

        newPopulation.push_back(elite);

        for (int i = 1;
             i < POPULATION_SIZE;
             i++)
        {
            Individual parent1 =
                selectParent(population);

            Individual parent2 =
                selectParent(population);

            Individual child =
                crossover(parent1, parent2);

            mutate(child, 0.02);

            newPopulation.push_back(child);
        }

        population = newPopulation;

    }

evaluatePopulation(population, maze);

Individual best =
    selectParent(population);

metrics.path =
    buildPath(best, maze);

Point finalPosition =
    simulateIndividual(best, maze);

metrics.found =
    (finalPosition == maze.dest);

metrics.cellsInspected =
    POPULATION_SIZE * GENERATIONS;

metrics.peakMemUnits =
    population.size();

metrics.pathLength =
    static_cast<int>(metrics.path.size()) - 1;

    auto endTime =
    std::chrono::high_resolution_clock::now();

metrics.runtimeMs =
    std::chrono::duration<double, std::milli>(
        endTime - startTime
    ).count();

    return metrics;
}

