#ifndef MEMETIC_H
#define MEMETIC_H

#include "geneticbase.h"

/**
 * Base class for memetic algorithms
 *  - Extends the genetic base with a common soft local search operator
 * @see GeneticBase
 * @see MH
 * @see Problem
 */
class MemeticBase : public GeneticBase
{
protected:
    /**
     * Constructs the common base for the memetic algorithms.
     *
     * @param cross Crossover operator to be used
     * @param pop_size Number of individuals in the population
     * @param t_size Number of individuals participating in each tournament
     * @param pcross Crossover probability
     * @param pmut Mutation probability
     */
    MemeticBase(CrossoverType cross,
                int pop_size,
                int t_size,
                double pcross,
                double pmut);

    /**
     * Applies a soft local search procedure to improve a solution.
     *
     * The method explores neighbor solutions by changing the cluster
     * assignment of selected positions and accepts improving moves.
     *
     * @param sol Solution to be improved
     * @param bestfit Fitness value of the current solution, updated in place
     * @param problem The problem being optimized
     * @param evals Counter of fitness evaluations, updated in place
     * @param maxevals Maximum number of evaluations allowed during the search
     * @param epsilon Maximum number of consecutive failures allowed
     */
    void softLocalSearch(tSolution<int> &sol,
                         double &bestfit,
                         Problem<int> &problem,
                         int &evals,
                         int maxevals,
                         int epsilon);

private:
    /**
     * Pure virtual optimize method.
     *
     * Each memetic variant must provide its own implementation.
     *
     * @param problem The problem to be optimized
     * @param maxevals Maximum number of fitness evaluations allowed
     * @return A result containing the best solution found, its fitness,
     * and the number of evaluations performed
     */
    ResultMH<int> optimize(Problem<int> &problem, int maxevals) override = 0;
};

#endif