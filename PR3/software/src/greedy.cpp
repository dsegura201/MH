#include <greedy.h>
#include <parproblem.h>
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <numeric>
#include <vector>

using namespace std;

/**
 * @brief Generates a random centroid inside the domain of each dimension.
 *
 * @param problem PAR problem instance.
 * @return Random centroid.
 */
static vector<double> randomCentroid(const PARProblem &problem)
{
    int n = problem.getNumInstances();
    int d = problem.getNumDimensions();

    vector<double> minVals(d, numeric_limits<double>::infinity());
    vector<double> maxVals(d, -numeric_limits<double>::infinity());

    for (int i = 0; i < n; i++)
    {
        const auto &x = problem.getInstance(i);
        for (int j = 0; j < d; j++)
        {
            // Update the minimum and maximum values for each dimension.
            minVals[j] = min(minVals[j], x[j]);
            maxVals[j] = max(maxVals[j], x[j]);
        }
    }

    vector<double> c(d, 0.0);
    for (int j = 0; j < d; j++)
    {
        // Generate a random value for each dimension within the min and max range.
        c[j] = Random::get(minVals[j], maxVals[j]);
    }

    return c;
}

/**
 * @brief Recomputes the centroid of each cluster from the current partition.
 *
 * Each centroid is updated as the average of the instances assigned
 * to its cluster.
 *
 * @param problem PAR problem instance.
 * @param sol Current clustering solution.
 * @return Updated centroids.
 */
static vector<vector<double>> recomputeCentroids(const PARProblem &problem,
                                                 const tSolution<int> &sol)
{
    int k = problem.getNumClusters();
    vector<vector<double>> centroids(k);

    // Recompute the centroids of each cluster.
    for (int c = 0; c < k; c++)
    {
        // Compute the centroid of cluster c using the problem's method.
        centroids[c] = problem.computeCentroid(sol, c);
    }

    return centroids;
}

// Greedy search for the PAR problem.
ResultMHInt GreedySearch::optimize(ProblemInt &problem, int maxevals)
{
    assert(maxevals > 0);

    PARProblem &par = dynamic_cast<PARProblem &>(problem);

    int n = par.getNumInstances();
    int k = par.getNumClusters();

    // Current solution: each position stores the assigned cluster
    tSolution<int> sol(n, -1);

    // --------------------------------------------------
    // Step 1: Generate k random initial centroids
    // --------------------------------------------------
    vector<vector<double>> centroids(k);
    for (int c = 0; c < k; c++)
    {
        centroids[c] = randomCentroid(par);
    }

    // Indices of instances to process in random order
    vector<int> indices(n);

    // Initialize indices with 0, 1, ..., n-1
    iota(indices.begin(), indices.end(), 0);

    bool changed = true;

    while (changed)
    {
        changed = false;

        // --------------------------------------------------
        // Step 2: Shuffle instance indices without repetition
        // --------------------------------------------------
        Random::shuffle(indices);

        // --------------------------------------------------
        // Step 3: Assign each instance greedily
        // --------------------------------------------------
        for (int z = 0; z < n; z++)
        {
            int i = indices[z];

            int bestCluster = -1;
            int bestInf = numeric_limits<int>::max();
            double bestDist = numeric_limits<double>::infinity();

            // Try all candidate clusters
            for (int c = 0; c < k; c++)
            {
                // Number of violated constraints if instance i is assigned to c
                int inf = par.infeasibilityIfAssigned(sol, i, c);

                // Distance from instance i to centroid c
                double dist = par.euclideanDistance(par.getInstance(i), centroids[c]);

                // First criterion: fewer violated constraints
                // Second criterion: shorter distance to centroid
                if (inf < bestInf || (inf == bestInf && dist < bestDist))
                {
                    bestInf = inf;
                    bestDist = dist;
                    bestCluster = c;
                }
            }

            // Check whether the assignment changed
            if (sol[i] != bestCluster)
            {
                sol[i] = bestCluster;
                changed = true;
            }
        }

        // Optional repair to guarantee valid clustering (no empty clusters)
        if (!par.isValid(sol))
        {
            par.fix(sol);
        }

        // --------------------------------------------------
        // Step 4: Update centroids
        // --------------------------------------------------
        centroids = recomputeCentroids(par, sol);
    }

    // Final evaluation of the constructed solution
    tFitness fit = par.fitness(sol);
    return ResultMHInt(sol, fit, 1);
}