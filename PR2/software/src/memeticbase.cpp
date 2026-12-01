#include "../inc/memeticbase.h"
#include <algorithm>

using namespace std;

// Constructor for the MemeticBase class
MemeticBase::MemeticBase(CrossoverType cross,
                         int pop_size,
                         int t_size,
                         double pcross,
                         double pmut)
    : GeneticBase(cross, pop_size, t_size, pcross, pmut)
{
}

// Soft local search method
void MemeticBase::softLocalSearch(tSolution<int> &sol,
                                  double &bestfit,
                                  Problem<int> &problem,
                                  int &evals,
                                  int maxevals,
                                  int epsilon)
{
    // Get the size of the solution and the range of values for each variable.
    int n = static_cast<int>(problem.getSolutionSize());
    auto range = problem.getSolutionDomainRange();

    // Build a list containing all solution positions.
    vector<int> rsi(n);
    for (int i = 0; i < n; i++)
    {
        rsi[i] = i;
    }

    // Shuffle the indices randomly to explore positions in random order.
    Random::shuffle(rsi);

    // Count how many consecutive positions fail to improve the solution.
    int failures = 0;
    int i = 0;

    // Copy of the current solution used to generate neighbors.
    tSolution<int> newsol = sol;

    while (failures < epsilon && i < n && evals < maxevals)
    {
        // Get the position to explore from the shuffled list.
        int p = rsi[i];

        // Store the original value of the current position to restore it later if needed.
        int oldvalue = sol[p];

        // Explore all possible values.
        for (int val = range.first; val <= range.second && evals < maxevals; val++)
        {
            // Generate a neighboring solution by changing position p.
            newsol[p] = val;

            // If the neighbor is invalid, restore the original value
            // and move to the next candidate value.
            if (!problem.isValid(newsol))
            {
                newsol[p] = sol[p];
                continue;
            }

            // Evaluate the valid neighboring solution.
            double fit = problem.fitness(newsol);
            evals++;

            // If the neighbor improves the current best fitness,
            // accept it as the new current solution.
            if (fit < bestfit)
            {
                sol = newsol;
                bestfit = fit;
            }
            else
            {
                // Otherwise, undo the change and keep exploring.
                newsol[p] = sol[p];
            }
        }

        // If the value at position p remains unchanged after exploring
        // all possible alternatives, count one failure.
        if (oldvalue == newsol[p])
        {
            failures++;
        }

        // Move to the next shuffled position.
        i++;
    }
}