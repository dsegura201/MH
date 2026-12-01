#include "randomsearch.h"
#include <cassert>

ResultMHInt RandomSearch::optimize(ProblemInt &problem, int maxevals)
{

  assert(maxevals > 0);

  // Best solution found
  tSolution<int> best_solution;
  tFitness best_fitness = std::numeric_limits<tFitness>::infinity();

  unsigned evaluations = 0;

  for (int i = 0; i < maxevals; i++)
  {

    // 1. Random solution
    tSolution<int> current = problem.createSolution();

    // 2. Ensure validity
    if (!problem.isValid(current))
    {
      problem.fix(current);
    }

    // 3. Evaluate
    tFitness current_fitness = problem.fitness(current);
    evaluations++;

    // 4. Update best
    if (current_fitness < best_fitness)
    {
      best_fitness = current_fitness;
      best_solution = current;
    }
  }

  // 5. Return result
  return ResultMHInt(best_solution, best_fitness, evaluations);
}