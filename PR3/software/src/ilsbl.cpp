#include "ilsbl.h"
#include "localsearch.h"
#include <cassert>

using namespace std;

// Mutation operator for ILS
tSolution<int> ILSBL::mutate(const tSolution<int> &solution, ProblemInt &problem)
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

// Implementation of the ILS-BL metaheuristic
ResultMHInt ILSBL::optimize(ProblemInt &problem, int maxevals)
{
    assert(maxevals > 0);

    // Number of local searches
    const int NUM_BL = 5;

    // Evaluations for each local search
    const int MAX_EVALS_BL = maxevals / NUM_BL;

    // Local search algorithm
    LocalSearch bl;

    // Generate random initial solution
    tSolution<int> initial = problem.createSolution();

    // Apply local search
    ResultMHInt currentResult = bl.optimize(problem, initial, MAX_EVALS_BL);

    // Best solution found
    tSolution<int> bestSolution = currentResult.solution;

    double bestFitness = currentResult.fitness;

    // Total evaluations
    unsigned totalEvaluations = currentResult.evaluations;

    for (int i = 1; i < NUM_BL; i++)
    {
        // Mutate best solution found so far
        tSolution<int> mutated = mutate(bestSolution, problem);

        // Apply local search to mutated solution
        ResultMHInt newResult = bl.optimize(problem, mutated, MAX_EVALS_BL);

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