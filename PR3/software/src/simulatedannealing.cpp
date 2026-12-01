#include "simulatedannealing.h"
#include <cmath>
#include <cassert> 

using namespace std;

// Cooling schedule function for simulated annealing.
double SimulatedAnnealing::coolTemperature(double temperature, double beta)
{
    return temperature / (1.0 + beta * temperature);
} 

// Optimize the problem using simulated annealing with a randomly generated initial solution.
ResultMHInt SimulatedAnnealing::optimize(ProblemInt &problem, int maxevals)
{
    // Generate random initial solution
    tSolution<int> initial = problem.createSolution();

    // Run simulated annealing
    return optimize(problem, initial, maxevals);
}

// Optimize the problem using simulated annealing starting from a given initial solution.
ResultMHInt SimulatedAnnealing::optimize(ProblemInt &problem, const tSolution<int> &initial_solution, int maxevals)
{
    assert(maxevals > 0);

    // Initial solution
    tSolution<int> current = initial_solution;

    // Ensure valid solution
    if (!problem.isValid(current))
    {
        problem.fix(current);
    }

    // Initial fitness
    double currentFitness = problem.fitness(current);

    // Best solution found
    tSolution<int> best = current;

    double bestFitness = currentFitness;

    // Number of evaluations
    unsigned evaluations = 1;

    // Problem information
    const int n = static_cast<int>(problem.getSolutionSize());
    const auto range = problem.getSolutionDomainRange();

    // Temperature parameters
    const double MU = 0.2;
    const double PHI = 0.3;

    // Initial temperature
    double T0 = (MU * currentFitness) / -log(PHI);

    // Final temperature
    const double FINAL_TEMPERATURE = 1e-3;
    double Tf = FINAL_TEMPERATURE;

    // Ensure Tf < T0
    if (Tf >= T0)
    {
        Tf = T0 * 1e-3;
    }

    const int maxNeighbors = 10 * n;
    const int maxSuccess = n;

    const int numberOfCoolings = maxevals / maxNeighbors;

    // Modified Cauchy cooling
    const double beta = (T0 - Tf) / (numberOfCoolings * T0 * Tf);

    // Current temperature
    double T = T0;

    while (evaluations < (unsigned)maxevals)
    {
        int neighbors = 0;
        int successes = 0;

        // Generate all possible moves (position, new cluster) 
        // excluding current cluster
        vector<pair<int, int>> moves;

        moves.reserve(n * (range.second - range.first));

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

        // Randomize exploration without repetition
        Random::shuffle(moves);

        for (const auto &move : moves)
        {
            // Stop conditions
            if (neighbors >= maxNeighbors || successes >= maxSuccess ||
                evaluations >= (unsigned)maxevals)
            {
                break;
            }

            const int position = move.first;

            const int newCluster = move.second;

            // Generate neighbor
            tSolution<int> neighbor = current;

            neighbor[position] = newCluster;

            // Validity check
            if (!problem.isValid(neighbor))
            {
                continue;
            }

            // Evaluate neighbor
            const double neighborFitness = problem.fitness(neighbor);

            evaluations++;
            neighbors++;

            // Fitness difference
            const double delta = neighborFitness - currentFitness;

            // Acceptance criterion
            // delta < 0: better solution, always accept
            if (delta < 0 || Random::get<double>(0.0, 1.0) <= exp(-delta / T))
            {
                // Accept solution
                current = neighbor;
                currentFitness = neighborFitness;
                successes++;

                // Update best solution
                if (currentFitness < bestFitness)
                {
                    best = current;
                    bestFitness = currentFitness;
                }
            }
        }

        // Stop condition
        if (successes == 0)
        {
            break;
        }

        // Cool temperature
        T = coolTemperature(T, beta);
    }

    return ResultMHInt(best, bestFitness, evaluations);
}