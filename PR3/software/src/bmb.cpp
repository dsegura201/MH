#include "bmb.h"
#include "localsearch.h"
#include <cassert>

using namespace std;

// Implementation of the Basic Multi-Start (BMB) metaheuristic 
ResultMHInt BasicMultiStart::optimize(ProblemInt &problem, int maxevals)
{
    assert(maxevals > 0);

    // Number of multi-start executions
    const int NUM_STARTS = 5;

    // Evaluations for each local search
    const int MAX_EVALS_BL = maxevals / NUM_STARTS;

    LocalSearch bl;

    // Initialize best solution and fitness
    tSolution<int> bestSolution;
    double bestFitness = numeric_limits<double>::infinity();

    // Total evaluations
    unsigned totalEvaluations = 0;

    for (int i = 0; i < NUM_STARTS; i++)
    {
        // Generate a random initial solution
        tSolution<int> initial = problem.createSolution();

        // Apply local search to the initial solution
        ResultMHInt result = bl.optimize(problem, initial, MAX_EVALS_BL);

        // Update best solution  
        if (result.fitness < bestFitness)
        {
            bestSolution = result.solution;
            bestFitness = result.fitness;
        }

        // Update total evaluations
        totalEvaluations += result.evaluations;
    }
    
    return ResultMHInt(bestSolution, bestFitness, totalEvaluations);
}