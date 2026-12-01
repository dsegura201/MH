#include "../inc/ambest.h"
#include <algorithm>

using namespace std;

// Constructor of the AmBest class
AmBest::AmBest(CrossoverType cross,
               int pop_size,
               int t_size,
               double pcross,
               double pmut)
    : MemeticBase(cross, pop_size, t_size, pcross, pmut)
{
}

// Main optimization method of the AmBest class
ResultMH<int> AmBest::optimize(Problem<int> &problem, int maxevals)
{
    // Safety check: the algorithm must be allowed to perform
    // at least one fitness evaluation.
    assert(maxevals > 0);

    // Counter of fitness evaluations.
    int evals = 0;

    // Generation counter.
    int generation = 0;

    // 1. Create the initial random population.
    initializePopulation(problem);

    // 2. Evaluate the initial population.
    vector<double> fitness = evaluatePopulation(problem, evals);

    // 3. Find the best individual in the initial population.
    int best_idx = findBestIndex(fitness);
    tSolution<int> best_solution = population[best_idx];
    double best_fit = fitness[best_idx];

    // 4. Main loop of the algorithm.
    while (evals < maxevals)
    {
        generation++;

        // 5. Select one parent for each position of the new population
        // using tournament selection.
        vector<tSolution<int>> selected(population_size);

        for (int i = 0; i < population_size; i++)
        {
            selected[i] = tournamentSelection(fitness);
        }

        // 6. Build the new population.
        vector<tSolution<int>> new_population(population_size);

        // Number of parent pairs that will perform crossover.
        int num_cross = static_cast<int>(pc * (population_size / 2));

        // Index used to insert offspring into the new population.
        int idx = 0;

        // Generate offspring pair by pair.
        for (int i = 0; i < population_size / 2; i++)
        {
            tSolution<int> p1 = selected[2 * i];
            tSolution<int> p2 = selected[2 * i + 1];

            tSolution<int> h1, h2;

            // Apply crossover only to the selected number of pairs.
            // The remaining pairs are copied unchanged.
            if (i < num_cross)
            {
                crossover(p1, p2, h1, h2);
            }
            else
            {
                h1 = p1;
                h2 = p2;
            }

            // Repair offspring in case they become invalid.
            problem.fix(h1);
            problem.fix(h2);

            // Store the offspring in the new population.
            new_population[idx++] = h1;

            if (idx < population_size)
            {
                new_population[idx++] = h2;
            }
        }

        // Number of variables in the solution.
        // Used later to define the epsilon parameter of local search.
        int n = static_cast<int>(problem.getSolutionSize());

        // 7. Apply mutation to a number of individuals
        // determined by the mutation probability.
        int num_mut = static_cast<int>(pm * population_size);

        for (int i = 0; i < num_mut; i++)
        {
            int ind = Random::get<int>(0, population_size - 1);
            mutation(new_population[ind], problem);
        }

        // 8. Evaluate the new population.
        vector<double> new_fitness = fitness;

        for (int i = 0; i < population_size && evals < maxevals; i++)
        {
            new_fitness[i] = problem.fitness(new_population[i]);
            evals++;
        }

        // 9. Elitism:
        // preserve the best solution found so far by replacing
        // the worst solution in the new population if necessary.
        int worst_idx = findWorstIndex(new_fitness);

        if (best_fit < new_fitness[worst_idx])
        {
            new_population[worst_idx] = best_solution;
            new_fitness[worst_idx] = best_fit;
        }

        // 10. Replace the old population with the new one.
        population = new_population;
        fitness = new_fitness;

        // 11. Every 10 generations, apply soft local search
        // only to the best 10% of the population.
        if (generation % 10 == 0)
        {
            int epsilon = static_cast<int>(0.1 * n);

            // Store the indices of all individuals.
            vector<int> indices(population_size);

            for (int i = 0; i < population_size; i++)
            {
                indices[i] = i;
            }

            // Sort the indices according to fitness in ascending order,
            // so the best individuals appear first.
            sort(indices.begin(),
                 indices.end(),
                 [&](int a, int b)
                 {
                     return fitness[a] < fitness[b];
                 });

            // Select the best 10% of the population.
            int num_best = static_cast<int>(0.1 * population_size);

            // Apply soft local search to those best individuals.
            for (int j = 0; j < num_best && evals < maxevals; j++)
            {
                int i = indices[j];
                softLocalSearch(population[i], fitness[i], problem, evals,
                                min(maxevals, evals + 100),
                                epsilon);
            }
        }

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