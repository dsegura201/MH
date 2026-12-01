#ifndef BMB_H
#define BMB_H

#include "mh.h"

using MHInt = MH<int>;
using ProblemInt = Problem<int>;
using ResultMHInt = ResultMH<int>;

/**
 * @class BasicMultiStart
 * @brief Implementation of the Basic Multi-Start Search (BMB)
 * metaheuristic for the PAR problem.
 *
 * @see MH
 * @see Problem
 */
class BasicMultiStart : public MHInt
{

public:
    /**
     * @brief Default constructor.
     */
    BasicMultiStart() = default;

    /**
     * @brief Default destructor.
     */
    virtual ~BasicMultiStart() = default;

    /**
     * @brief Executes the Basic Multi-Start algorithm.
     *
     * @param problem The problem instance to optimize.
     * @param maxevals Maximum number of evaluations allowed.
     *
     * @return A structure containing:
     * - the best solution found,
     * - its fitness value,
     * - and the number of evaluations performed.
     */
    virtual ResultMHInt optimize(ProblemInt &problem, int maxevals) override;
};

#endif