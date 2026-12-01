#ifndef AMALL_H
#define AMALL_H

#include "memeticbase.h"

/**
 * Implementation of the AM-All memetic algorithm
 *
 * @see MemeticBase
 * @see GeneticBase
 * @see MH
 * @see Problem
 */
class AmAll : public MemeticBase
{
public:
    /**
     * Constructs the AM-All memetic algorithm with the given parameters.
     *
     * @param cross Crossover operator to be used
     * @param pop_size Number of individuals in the population
     * @param t_size Number of individuals participating in each tournament
     * @param pcross Crossover probability
     * @param pmut Mutation probability
     */
    AmAll(CrossoverType cross,
          int pop_size,
          int t_size,
          double pcross,
          double pmut);

    /**
     * Executes the AM-All memetic algorithm on the given problem.
     *
     * @param problem The problem to be optimized
     * @param maxevals Maximum number of fitness evaluations allowed
     * @return A result containing the best solution found, its fitness,
     * and the number of evaluations performed
     */
    ResultMH<int> optimize(Problem<int> &problem, int maxevals) override;
};

#endif