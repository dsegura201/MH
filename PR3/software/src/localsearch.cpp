#include "localsearch.h"
#include "parproblem.h"
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

using namespace std;

// Local Search using a random initial solution.
ResultMHInt LocalSearch::optimize(ProblemInt &problem, int maxevals)
{
    // Generate random initial solution
    tSolution<int> initial = problem.createSolution();

    // Run local search from that solution
    return optimize(problem, initial, maxevals);
}

// Local Search given an initial solution.
ResultMHInt LocalSearch::optimize(ProblemInt &problem, const tSolution<int> &initial_solution, int maxevals)
{
    assert(maxevals > 0);

    // ========================================================
    // 1. PROBLEM INFORMATION
    // ========================================================
    int n = static_cast<int>(problem.getSolutionSize());

    auto range = problem.getSolutionDomainRange();

    int k = range.second - range.first + 1;

    // ========================================================
    // 2. INITIAL SOLUTION
    // --------------------------------------------------------
    // Solution representation:
    // S[i] = cluster assigned to instance i
    // ========================================================
    tSolution<int> current = initial_solution;

    // Ensure validity
    if (!problem.isValid(current))
    {
        problem.fix(current);
    }

    // ========================================================
    // 3. INITIAL FITNESS
    // --------------------------------------------------------
    // fitness = deviation + lambda * infeasibility
    // ========================================================
    tFitness currentFitness = problem.fitness(current);

    // Number of evaluations
    unsigned evaluations = 1;

    // Controls whether an improving move was found
    bool improved = true;

    // ========================================================
    // 4. LOCAL SEARCH MAIN LOOP
    // ========================================================
    while (improved && evaluations < (unsigned)maxevals)
    {
        improved = false;

        // ====================================================
        // 5. GENERATE VIRTUAL NEIGHBORHOOD
        // ----------------------------------------------------
        // Neighborhood moves:
        // (position, new_cluster)
        // ====================================================
        vector<pair<int, int>> moves;

        moves.reserve(n * (k - 1));

        for (int i = 0; i < n; i++)
        {
            for (int c = range.first; c <= range.second; c++)
            {
                // Ignore current cluster
                if (c != current[i])
                {
                    moves.emplace_back(i, c);
                }
            }
        }

        // ====================================================
        // 6. RANDOMIZED EXPLORATION
        // ----------------------------------------------------
        // Explore neighbors in random order
        // ====================================================
        Random::shuffle(moves);

        // ====================================================
        // 7. FIRST IMPROVEMENT STRATEGY
        // ====================================================
        for (const auto &move : moves)
        {
            // Stop if evaluation limit reached
            if (evaluations >= (unsigned)maxevals)
            {
                break;
            }

            int position = move.first;

            int newCluster = move.second;

            int oldCluster = current[position];

            // =================================================
            // 8. APPLY MOVE
            // =================================================
            current[position] = newCluster;

            // =================================================
            // 9. VALIDITY CHECK
            // -------------------------------------------------
            // Solutions with empty clusters are not allowed
            // =================================================
            if (!problem.isValid(current))
            {
                current[position] = oldCluster;
                continue;
            }

            // =================================================
            // 10. EVALUATE NEIGHBOR
            // =================================================
            tFitness neighborFitness = problem.fitness(current);

            evaluations++;

            // =================================================
            // 11. ACCEPT IMPROVEMENT
            // -------------------------------------------------
            // First-improvement criterion
            // =================================================
            if (neighborFitness < currentFitness)
            {
                currentFitness = neighborFitness;

                improved = true;

                // Stop neighborhood exploration
                break;
            }

            // =================================================
            // 12. UNDO MOVE
            // =================================================
            current[position] = oldCluster;
        }
    }

    // ========================================================
    // 13. RETURN BEST SOLUTION FOUND
    // ========================================================
    return ResultMHInt(current, currentFitness, evaluations);
}