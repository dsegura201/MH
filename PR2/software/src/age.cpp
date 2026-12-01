#include "../inc/age.h"
#include <cassert>

using namespace std;

// Constructor for the AGG class

// QUE LOS COMENTARIOS SEAN COMO /////1.... ETC/// COMO EN EL GREEDY D CADA PASO ANDA

Age::Age(CrossoverType cross,
         int pop_size,
         int t_size,
         double pcross,
         double pmut)
    : GeneticBase(cross, pop_size, t_size, pcross, pmut)
{
}

// This method implements the AGE algorithm.
ResultMH<int> Age::optimize(Problem<int> &problem, int maxevals)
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
        // Each iteration evaluates 2 offspring.
        // If there are not enough evaluations left, stop.
        if (evals + 2 > maxevals)
        {
            break;
        }

        // 5. Parent selection by tournament.
        // Two solutions are selected from the population to be crossed.
        tSolution<int> p1 = tournamentSelection(fitness);
        tSolution<int> p2 = tournamentSelection(fitness);

        // These will store the two offspring.
        tSolution<int> h1, h2;

        // 6. Crossover.
        // It combines genetic information from p1 and p2
        // to generate two new offspring h1 and h2.
        // The actual crossover used can be UNIFORM or SEGMENT.
        crossover(p1, p2, h1, h2);

        // 7. Repair step.
        // If crossover creates invalid solutions, they are repaired.
        problem.fix(h1);
        problem.fix(h2);

        // 8. Mutation of the first offspring.
        // With probability pm, the solution is slightly modified.
        // Mutation is used to add diversity and avoid stagnation.
        if (Random::get<double>(0.0, 1.0) < pm)
        {
            mutation(h1, problem);
            problem.fix(h1);
        }

        // 9. Mutation of the second offspring.
        if (Random::get<double>(0.0, 1.0) < pm)
        {
            mutation(h2, problem);
            problem.fix(h2);
        }

        // 10. Evaluate the fitness of both offspring.
        double f1 = problem.fitness(h1);
        double f2 = problem.fitness(h2);

        // Two more evaluations have been used.
        evals += 2;

        // 11. Find the two worst individuals in the current population.
        // Since the problem is minimized, the worst ones are those
        // with the highest fitness values.
        auto worst = findTwoWorstIndices(fitness);
        int worst1 = worst.first;
        int worst2 = worst.second;

        // 12. Replacement step.
        // If the first offspring is better than the worst individual,
        // it replaces it.
        if (f1 < fitness[worst1])
        {
            population[worst1] = h1;
            fitness[worst1] = f1;
        }

        // If the second offspring is better than the second worst individual,
        // it replaces it.
        if (f2 < fitness[worst2])
        {
            population[worst2] = h2;
            fitness[worst2] = f2;
        }

        // 13. Update the global best solution found so far.
        best_idx = findBestIndex(fitness);
        if (fitness[best_idx] < best_fit)
        {
            best_fit = fitness[best_idx];
            best_solution = population[best_idx];
        }
    }

    return ResultMH<int>(best_solution, best_fit, evals);
}