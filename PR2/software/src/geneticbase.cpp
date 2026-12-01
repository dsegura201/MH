#include "../inc/geneticbase.h"
#include <algorithm>

using namespace std;

GeneticBase::GeneticBase(CrossoverType cross,
                         int pop_size,
                         int t_size,
                         double pcross,
                         double pmut)
    : population_size(pop_size),
      tournament_size(t_size),
      pc(pcross),
      pm(pmut),
      crossover_type(cross)
{
}

// This method initializes the population with random solutions created by the problem.
void GeneticBase::initializePopulation(Problem<int> &problem)
{
    population.clear();

    for (int i = 0; i < population_size; i++)
    {
        // Each solution is created randomly by the problem.
        population.push_back(problem.createSolution());
    }
}

// This method evaluates the whole population and returns a vector with the fitness values.
vector<double> GeneticBase::evaluatePopulation(Problem<int> &problem, int &evals)
{
    vector<double> fitness(population_size);

    for (int i = 0; i < population_size; i++)
    {
        fitness[i] = problem.fitness(population[i]);
        evals++;
    }

    return fitness;
}

// This method implements tournament selection.
tSolution<int> GeneticBase::tournamentSelection(const vector<double> &fitness)
{
    // Start with one random individual as the current tournament winner.
    int best_idx = Random::get<int>(0, population_size - 1);
    double best_fit = fitness[best_idx];

    // Compare it against other random individuals from the tournament.
    for (int i = 1; i < tournament_size; i++)
    {
        int idx = Random::get<int>(0, population_size - 1);

        // Since the problem is minimized, lower fitness means better solution.
        if (fitness[idx] < best_fit)
        {
            best_fit = fitness[idx];
            best_idx = idx;
        }
    }

    return population[best_idx];
}

// This method implements uniform crossover.
void GeneticBase::crossoverUniform(const tSolution<int> &p1,
                                   const tSolution<int> &p2,
                                   tSolution<int> &h1,
                                   tSolution<int> &h2)
{
    // Number of genes in each parent solution.
    int n = static_cast<int>(p1.size());

    // Resize offspring so they match the size of the parents.
    h1.resize(n);
    h2.resize(n);

    // For each gene, randomly decide whether to keep or swap parent values.
    for (int i = 0; i < n; i++)
    {
        if (Random::get<double>(0.0, 1.0) < 0.5)
        {
            h1[i] = p1[i];
            h2[i] = p2[i];
        }
        else
        {
            h1[i] = p2[i];
            h2[i] = p1[i];
        }
    }
}

// This method implements mutation by randomly changing one gene of the solution.
void GeneticBase::mutation(tSolution<int> &sol, Problem<int> &problem)
{
    // Get the number of genes and the valid domain of each gene.
    int n = static_cast<int>(sol.size());
    auto range = problem.getSolutionDomainRange();
    int min_value = range.first;
    int max_value = range.second;

    // Choose a random position to mutate.
    int pos = Random::get<int>(0, n - 1);

    // Keep the current value and generate a different new value.
    int old_value = sol[pos];
    int new_value = old_value;

    while (new_value == old_value)
    {
        new_value = Random::get<int>(min_value, max_value);
    }

    // Apply the mutation by changing the selected gene.
    sol[pos] = new_value;

    // Repair the solution if the mutation makes it invalid.
    if (!problem.isValid(sol))
    {
        problem.fix(sol);
    }
}

// This method implements segment crossover.
void GeneticBase::crossoverSegment(const tSolution<int> &p1,
                                   const tSolution<int> &p2,
                                   tSolution<int> &h1,
                                   tSolution<int> &h2)
{
    // Number of genes in each parent solution.
    int n = static_cast<int>(p1.size());

    // Resize offspring so they match the size of the parents.
    h1.resize(n);
    h2.resize(n);

    // Select the starting position and the segment length.
    int pos = Random::get<int>(0, n - 1);
    int fn = Random::get<int>(1, max(1, n / 3));

    // Compute the segment limits.
    int minpos = pos;
    int final = pos + fn - 1;
    int maxpos = min(n - 1, final);

    // Mark which positions belong to the fixed segment.
    vector<bool> in_segment(n, false);

    // Copy the selected segment directly from each parent to its offspring.
    for (int i = minpos; i <= maxpos; i++)
    {
        h1[i] = p1[i];
        h2[i] = p2[i];
        in_segment[i] = true;
    }

    // If the segment exceeds the end of the chromosome, wrap around.
    if (final >= n)
    {
        int finalrem = final % n;

        for (int i = 0; i <= finalrem; i++)
        {
            h1[i] = p1[i];
            h2[i] = p2[i];
            in_segment[i] = true;
        }
    }

    // For the remaining positions, randomly inherit the gene
    // either from the same parent or from the opposite one.
    for (int i = 0; i < n; i++)
    {
        if (!in_segment[i])
        {
            if (Random::get<double>(0.0, 1.0) <= 0.5)
            {
                h1[i] = p1[i];
                h2[i] = p2[i];
            }
            else
            {
                h1[i] = p2[i];
                h2[i] = p1[i];
            }
        }
    }
}

// This method performs crossover by calling the appropriate crossover function
void GeneticBase::crossover(const tSolution<int> &p1,
                            const tSolution<int> &p2,
                            tSolution<int> &h1,
                            tSolution<int> &h2)
{
    // Depending on the crossover type, call the corresponding crossover function.
    if (crossover_type == UNIFORM)
    {
        crossoverUniform(p1, p2, h1, h2);
    }
    else
    {
        crossoverSegment(p1, p2, h1, h2);
    }
}

// This method finds the index of the best solution in the population based on fitness values.
int GeneticBase::findBestIndex(const vector<double> &fitness) const
{
    int best_idx = 0;

    for (int i = 1; i < population_size; i++)
    {
        // Since the problem is minimized, lower fitness means better solution.
        if (fitness[i] < fitness[best_idx])
        {
            best_idx = i;
        }
    }

    return best_idx;
}

// This method finds the index of the worst solution in the population based on fitness values.
int GeneticBase::findWorstIndex(const vector<double> &fitness) const
{
    int worst_idx = 0;

    for (int i = 1; i < population_size; i++)
    {
        // Since the problem is minimized, higher fitness means worse solution.
        if (fitness[i] > fitness[worst_idx])
        {
            worst_idx = i;
        }
    }

    return worst_idx;
}

// This method finds the indices of the two worst solutions in the population based on fitness values.
pair<int, int> GeneticBase::findTwoWorstIndices(const vector<double> &fitness) const
{
    int worst1 = 0;
    int worst2 = 1;

    // Ensure worst1 is the index of the worst solution and worst2 is the second worst.
    if (fitness[worst2] > fitness[worst1])
    {
        swap(worst1, worst2);
    }

    // Iterate through the population to find the two worst solutions.
    for (int i = 2; i < population_size; i++)
    {
        // Since the problem is minimized, higher fitness means worse solution.
        if (fitness[i] > fitness[worst1])
        {
            worst2 = worst1;
            worst1 = i;
        }
        // If the current solution is worse than the second worst but not worse than the worst,
        // update the second worst index.
        else if (fitness[i] > fitness[worst2])
        {
            worst2 = i;
        }
    }

    return {worst1, worst2};
}