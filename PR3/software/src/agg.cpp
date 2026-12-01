#include "../inc/agg.h"
#include <cassert>

using namespace std;

// Constructor for the AGG class
Agg::Agg(CrossoverType cross,
         int pop_size,
         int t_size,
         double pcross,
         double pmut)
    : GeneticBase(cross, pop_size, t_size, pcross, pmut)
{
}

// This method implements the AGG algorithm.
ResultMH<int> Agg::optimize(Problem<int> &problem, int maxevals)
{
    assert(maxevals > 0);
    int evals = 0;

    // 1. Create the initial random population.
    initializePopulation(problem);

    // 2. Evaluate the whole initial population.
    // fitness[i] stores the fitness value of population[i].
    vector<double> fitness = evaluatePopulation(problem, evals);

    // 3. Find the best individual in the initial population.
    // Since this problem is minimized, the best one is the one
    // with the lowest fitness value.
    int best_idx = findBestIndex(fitness);
    tSolution<int> best_solution = population[best_idx];
    double best_fit = fitness[best_idx];

    while (evals < maxevals)
    {
        // In AGG, a full new population must be evaluated.
        // If there are not enough evaluations left, stop.
        if (evals + population_size > maxevals)
        {
            break;
        }

        // 5. Selection.
        // A new set of parents is selected from the current population
        // using tournament selection.
        vector<tSolution<int>> selected(population_size);

        for (int i = 0; i < population_size; i++)
        {
            selected[i] = tournamentSelection(fitness);
        }

        // 6. Create the new population.
        vector<tSolution<int>> new_population(population_size);

        // Number of parent pairs.
        int num_pairs = population_size / 2;

        // Number of pairs that will actually perform crossover.
        // The rest will simply be copied.
        int num_cross = static_cast<int>(pc * num_pairs);

        // Index used to insert offspring into the new population.
        int idx = 0;

        for (int i = 0; i < num_pairs; i++)
        {
            // Take two selected parents.
            tSolution<int> p1 = selected[2 * i];
            tSolution<int> p2 = selected[2 * i + 1];

            // These will store the two offspring.
            tSolution<int> h1, h2;

            // 7. Crossover.
            // If this pair is selected for crossover, generate two offspring
            // by combining both parents.
            if (i < num_cross)
            {
                crossover(p1, p2, h1, h2);

                // Repair offspring in case crossover produced invalid solutions.
                problem.fix(h1);
                problem.fix(h2);
            }
            else
            {
                // If crossover is not applied, copy the parents directly.
                h1 = p1;
                h2 = p2;
            }

            // Insert offspring into the new population.
            new_population[idx++] = h1;
            if (idx < population_size)
            {
                new_population[idx++] = h2;
            }
        }

        // 8. Mutation.
        // Compute the expected number of mutations from the mutation probability.
        int num_mut = static_cast<int>(pm * population_size);

        for (int i = 0; i < num_mut; i++)
        {
            // Choose a random individual in the new population
            // and mutate it.
            int ind = Random::get<int>(0, population_size - 1);
            mutation(new_population[ind], problem);
        }

        // 9. Evaluate the new population.
        vector<double> new_fitness(population_size);

        for (int i = 0; i < population_size; i++)
        {
            new_fitness[i] = problem.fitness(new_population[i]);
        }

        // A full population has been evaluated.
        evals += population_size;

        // 10. Elitism.
        // Find the worst individual in the new population.
        int worst_idx = findWorstIndex(new_fitness);

        // If the best solution from the previous population is better,
        // replace the worst individual with it.
        // This ensures the global best solution is not lost.
        if (best_fit < new_fitness[worst_idx])
        {
            new_population[worst_idx] = best_solution;
            new_fitness[worst_idx] = best_fit;
        }

        // 11. Replace the old population with the new one.
        population = new_population;
        fitness = new_fitness;

        // 12. Update the global best solution found so far.
        best_idx = findBestIndex(fitness);
        if (fitness[best_idx] < best_fit)
        {
            best_fit = fitness[best_idx];
            best_solution = population[best_idx];
        }
    }

    return ResultMH<int>(best_solution, best_fit, evals);
}