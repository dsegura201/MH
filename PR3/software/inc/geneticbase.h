#ifndef GENETIC_H
#define GENETIC_H

#include <vector>
#include "../common/mh.h"
#include "../common/problem.h"
#include "../common/random.hpp"
#include "../common/solution.h"

/**
 * Types of crossover operators available for the genetic algorithms.
 */
enum CrossoverType
{
    UNIFORM,
    SEGMENT
};

/**
 * Base class for genetic algorithms
 *
 * @see MH
 * @see Problem
 */
class GeneticBase : public MH<int>
{
protected:
    /**
     * Population size used by the algorithm.
     */
    int population_size;

    /**
     * Number of individuals participating in each tournament.
     */
    int tournament_size;

    /**
     * Crossover probability.
     */
    double pc;

    /**
     * Mutation probability.
     */
    double pm;

    /**
     * Crossover operator used by the algorithm.
     */
    CrossoverType crossover_type;

    /**
     * Current population of solutions.
     */
    std::vector<tSolution<int>> population;

    /**
     * Constructs the common base for the genetic algorithms.
     *
     * @param cross Crossover operator to be used
     * @param pop_size Number of individuals in the population
     * @param t_size Number of individuals participating in each tournament
     * @param pcross Crossover probability
     * @param pmut Mutation probability
     */
    GeneticBase(CrossoverType cross,
                int pop_size,
                int t_size,
                double pcross,
                double pmut);

    /**
     * Generates the initial random population.
     *
     * @param problem The problem used to create valid random solutions
     */
    void initializePopulation(Problem<int> &problem);

    /**
     * Evaluates the fitness of the whole population.
     *
     * @param problem The problem used to evaluate the solutions
     * @param evals Counter of fitness evaluations, updated in place
     * @return A vector containing the fitness value of each individual
     */
    std::vector<double> evaluatePopulation(Problem<int> &problem, int &evals);

    /**
     * Selects one individual using tournament selection.
     *
     * @param fitness Fitness values of the current population
     * @return The selected solution
     */
    tSolution<int> tournamentSelection(const std::vector<double> &fitness);

    /**
     * Applies uniform crossover to two parent solutions.
     *
     * @param p1 First parent
     * @param p2 Second parent
     * @param h1 First offspring generated
     * @param h2 Second offspring generated
     */
    void crossoverUniform(const tSolution<int> &p1,
                          const tSolution<int> &p2,
                          tSolution<int> &h1,
                          tSolution<int> &h2);

    /**
     * Applies segment crossover to two parent solutions.
     *
     * @param p1 First parent
     * @param p2 Second parent
     * @param h1 First offspring generated
     * @param h2 Second offspring generated
     */
    void crossoverSegment(const tSolution<int> &p1,
                          const tSolution<int> &p2,
                          tSolution<int> &h1,
                          tSolution<int> &h2);

    /**
     * Applies the configured crossover operator to two parent solutions.
     *
     * @param p1 First parent
     * @param p2 Second parent
     * @param h1 First offspring generated
     * @param h2 Second offspring generated
     */
    void crossover(const tSolution<int> &p1,
                   const tSolution<int> &p2,
                   tSolution<int> &h1,
                   tSolution<int> &h2);

    /**
     * Applies mutation to a solution.
     *
     * @param sol Solution to be mutated
     * @param problem The problem used to validate and repair the solution
     */
    void mutation(tSolution<int> &sol, Problem<int> &problem);

    /**
     * Returns the index of the best individual in the population.
     *
     * @param fitness Fitness values of the current population
     * @return Index of the best individual
     */
    int findBestIndex(const std::vector<double> &fitness) const;

    /**
     * Returns the index of the worst individual in the population.
     *
     * @param fitness Fitness values of the current population
     * @return Index of the worst individual
     */
    int findWorstIndex(const std::vector<double> &fitness) const;

    /**
     * Returns the indices of the two worst individuals in the population.
     *
     * @param fitness Fitness values of the current population
     * @return A pair containing the indices of the two worst individuals
     */
    std::pair<int, int> findTwoWorstIndices(const std::vector<double> &fitness) const;
};

#endif