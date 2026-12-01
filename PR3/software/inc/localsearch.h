#pragma once

#include <mh.h>

using MHInt = MH<int>;
using ProblemInt = Problem<int>;
using ResultMHInt = ResultMH<int>;

/**
 * Implementation of the Local Search algorithm (BL)
 * for the PAR problem.
 *
 * @see MH
 * @see Problem
 */
class LocalSearch : public MHInt
{

public:
    LocalSearch() : MH() {}
    virtual ~LocalSearch() {}

    /**
     * Performs local search starting from
     * a randomly generated solution.
     *
     * @param problem The problem to optimize
     * @param maxevals Maximum number of fitness evaluations
     * @return Best solution found and its fitness
     */
    virtual ResultMHInt optimize(ProblemInt &problem, int maxevals) override;

    /**
     * Performs local search starting from
     * a given initial solution.
     *
     * @param problem The problem to optimize
     * @param initial_solution Initial solution to improve
     * @param maxevals Maximum number of fitness evaluations
     * @return Best solution found and its fitness
     */
    ResultMHInt optimize(ProblemInt &problem, const tSolution<int> &initial_solution, int maxevals);
};