#include "ilses.h"
#include "simulatedannealing.h"
#include <cassert>

using namespace std;

// Mutation operator for ILS
tSolution<int> ILSES::mutate(const tSolution<int> &solution, ProblemInt &problem)
{
    // Copy solution
    tSolution<int> mutated = solution;

    // Problem size
    const int n = static_cast<int>(problem.getSolutionSize());

    // Domain range
    const auto range = problem.getSolutionDomainRange();

    // Mutate 20% of the solution
    const int NUM_MUTATIONS = static_cast<int>(0.2 * n);

    for (int i = 0; i < NUM_MUTATIONS; i++)
    {
        bool validMove = false;

        while (!validMove)
        {
            // Random position
            const int position = Random::get(0, n - 1);

            // Current cluster
            const int oldCluster = mutated[position];

            int newCluster = oldCluster;

            // Generate different cluster
            while (newCluster == oldCluster)
            {
                newCluster = Random::get(range.first,
                                         range.second);
            }

            // Apply mutation
            mutated[position] = newCluster;

            // Check validity
            if (problem.isValid(mutated))
            {
                validMove = true;
            }
            else
            {
                // Undo mutation
                mutated[position] = oldCluster;
            }
        }
    }

    return mutated;
}

// Implementation of the ILS-ES metaheuristic
ResultMHInt ILSES::optimize(ProblemInt &problem, int maxevals)
{
    assert(maxevals > 0);

    // Number of simulated annealing applications
    const int NUM_ES = 5;

    // Evaluations for each simulated annealing execution
    const int MAX_EVALS_ES = maxevals / NUM_ES;

    // Simulated annealing algorithm
    SimulatedAnnealing es;

    // Generate random initial solution
    tSolution<int> initial = problem.createSolution();

    // Apply simulated annealing
    ResultMHInt currentResult = es.optimize(problem, initial, MAX_EVALS_ES);

    // Best solution found
    tSolution<int> bestSolution = currentResult.solution;

    double bestFitness = currentResult.fitness;

    // Total evaluations
    unsigned totalEvaluations = currentResult.evaluations;

    for (int i = 1; i < NUM_ES; i++)
    {
        // Mutate best solution found so far
        tSolution<int> mutated = mutate(bestSolution, problem);

        // Apply simulated annealing to mutated solution
        ResultMHInt newResult = es.optimize(problem, mutated, MAX_EVALS_ES);

        // Update evaluations
        totalEvaluations += newResult.evaluations;

        // Criterion of the best
        if (newResult.fitness < bestFitness)
        {
            bestSolution = newResult.solution;
            bestFitness = newResult.fitness;
        }
    }

    return ResultMHInt(bestSolution, bestFitness, totalEvaluations);
}