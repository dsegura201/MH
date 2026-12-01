#ifndef AMRAND_H
#define AMRAND_H

#include "memeticbase.h"

/**
 * Implementation of the AM-Rand memetic algorithm
 *
 * @see MemeticBase
 * @see GeneticBase
 * @see MH
 * @see Problem
 */
class AmRand : public MemeticBase
{
public:
    /**
     * Constructs the AM-Rand memetic algorithm with the given parameters.
     *
     * @param cross Crossover operator to be used
     * @param pop_size Number of individuals in the population
     * @param t_size Number of individuals participating in each tournament
     * @param pcross Crossover probability
     * @param pmut Mutation probability
     */
    AmRand(CrossoverType cross,
           int pop_size,
           int t_size,
           double pcross,
           double pmut);

    /**
     * Executes the AM-Rand memetic algorithm on the given problem.
     *
     * @param problem The problem to be optimized
     * @param maxevals Maximum number of fitness evaluations allowed
     * @return A result containing the best solution found, its fitness,
     * and the number of evaluations performed
     */
    ResultMH<int> optimize(Problem<int> &problem, int maxevals) override;
};

#endif