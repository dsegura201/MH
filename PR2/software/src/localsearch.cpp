#include "localsearch.h"
#include "parproblem.h"

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

using namespace std;

// Performs local search using a first-improvement strategy
ResultMHInt LocalSearch::optimize(ProblemInt &problem, int maxevals)
{
    assert(maxevals > 0);

    int n = static_cast<int>(problem.getSolutionSize());
    auto range = problem.getSolutionDomainRange();
    int k = range.second - range.first + 1;

    // ============================================================
    // 1. REPRESENTATION SCHEME
    // ------------------------------------------------------------
    // Solution S: vector of size n
    // Each position i contains the cluster assigned to instance i
    // Values are in {0, ..., k-1}
    // ============================================================
    tSolution<int> current(n);

    // ============================================================
    // 2. INITIAL SOLUTION GENERATION
    // ------------------------------------------------------------
    // Generate a random solution ensuring:
    // - each position has a value in {0,...,k-1}
    // - no cluster is empty
    // ============================================================
    current = problem.createSolution();

    if (!problem.isValid(current))
        problem.fix(current);

    // ============================================================
    // 3. OBJECTIVE FUNCTION
    // ------------------------------------------------------------
    // fitness = deviation + lambda * infeasibility
    // We minimize this value
    // ============================================================
    tFitness currentFitness = problem.fitness(current);

    // Number of fitness evaluations performed
    unsigned evaluations = 1;

    // Flag to control improvement
    bool improved = true;

    // ============================================================
    // 4. LOCAL SEARCH LOOP (First Improvement)
    // ------------------------------------------------------------
    // Repeat until:
    // - no improvement in the whole neighborhood
    // - OR maxevals reached
    // ============================================================
    while (improved && evaluations < (unsigned)maxevals)
    {
        improved = false;

        // ========================================================
        // 5. NEIGHBOR GENERATION SCHEME
        // --------------------------------------------------------
        // Neighborhood defined by:
        // changing cluster of one instance i to another cluster c
        // with c != current[i]
        // (virtual neighborhood: pairs (i, c))
        // ========================================================
        vector<pair<int, int>> moves;
        moves.reserve(n * (k - 1));

        for (int i = 0; i < n; i++)
        {
            for (int c = range.first; c <= range.second; c++)
            {
                if (c != current[i])
                {
                    moves.emplace_back(i, c);
                }
            }
        }

        // ========================================================
        // 6. NEIGHBORHOOD EXPLORATION
        // --------------------------------------------------------
        // Explore neighborhood in RANDOM order
        // (as required by the guideline and seminar)
        // ========================================================
        Random::shuffle(moves);

        // ========================================================
        // 7. FIRST IMPROVEMENT STRATEGY
        // --------------------------------------------------------
        // Evaluate neighbors one by one and stop at the first
        // improving solution
        // ========================================================
        for (const auto &move : moves)
        {
            int i = move.first;
            int newCluster = move.second;
            int oldCluster = current[i];

            // Apply move
            current[i] = newCluster;

            // Check constraint: no empty clusters allowed
            if (!problem.isValid(current))
            {
                current[i] = oldCluster;
                continue;
            }

            // Evaluate neighbor solution
            tFitness neighborFitness = problem.fitness(current);
            evaluations++;

            // ====================================================
            // 8. ACCEPTANCE CRITERION
            // ----------------------------------------------------
            // Accept ONLY if fitness improves
            // ====================================================
            if (neighborFitness < currentFitness)
            {
                currentFitness = neighborFitness;
                improved = true;
                break; // FIRST IMPROVEMENT
            }

            // Undo move if not accepted
            current[i] = oldCluster;

            // Stop if evaluation limit reached
            if (evaluations >= (unsigned)maxevals)
                break;
        }
    }

    return ResultMHInt(current, currentFitness, evaluations);
}