#ifndef AGG_H
#define AGG_H

#include "geneticbase.h"

/**
 * Implementation of the Generational Genetic Algorithm (AGG)
 *
 * @see GeneticBase
 * @see MH
 * @see Problem
 */
class Agg : public GeneticBase
{
public:
    /**
     * Constructs a generational genetic algorithm with the given parameters.
     *
     * @param cross Crossover operator to be used
     * @param pop_size Number of individuals in the population
     * @param t_size Number of individuals participating in each tournament
     * @param pcross Crossover probability
     * @param pmut Mutation probability
     */
    Agg(CrossoverType cross,
        int pop_size,
        int t_size,
        double pcross,
        double pmut);

    /**
     * Executes the generational genetic algorithm on the given problem.
     *
     * @param problem The problem to be optimized
     * @param maxevals Maximum number of fitness evaluations allowed
     * @return A result containing the best solution found, its fitness,
     * and the number of evaluations performed
     */
    ResultMH<int> optimize(Problem<int> &problem, int maxevals) override;
};

#endif