#pragma once
#include <mh.h>

using namespace std;

/**
 * Implementation of the Local Search algorithm (BL)
 *  - Improves an initial solution by exploring its neighborhood
 *  - Uses a first-improvement strategy
 *
 * @see MH
 * @see Problem
 */
using MHInt = MH<int>;
using ProblemInt = Problem<int>;
using ResultMHInt = ResultMH<int>;

class LocalSearch : public MHInt
{

public:
    LocalSearch() : MH() {}
    virtual ~LocalSearch() {}

    /**
     * Performs local search starting from an initial solution.
     *
     * @param problem The problem to be optimized
     * @param maxevals Maximum number of fitness evaluations allowed
     * @return A pair containing the best solution found and its fitness
     */
    virtual ResultMHInt optimize(ProblemInt &problem, int maxevals) override;
};