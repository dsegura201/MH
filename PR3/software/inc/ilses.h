#ifndef ILSES_H
#define ILSES_H

#include "mh.h"
#include "parproblem.h"

using MHInt = MH<int>;
using ProblemInt = Problem<int>;
using ResultMHInt = ResultMH<int>;

/**
 * @class ILSES
 * @brief Implementation of the Iterated Local Search with
 * Simulated Annealing (ILS-ES) metaheuristic for the PAR problem.
 * 
 * @see MH
 * @see Problem
 */
class ILSES : public MHInt
{

private:
    /**
     * @brief Applies the mutation operator to a solution.
     *
     * @param solution Solution to mutate.
     * @param problem Problem instance used to validate or repair the solution.
     *
     * @return Mutated solution.
     */
    tSolution<int> mutate(const tSolution<int> &solution,
                          ProblemInt &problem);

public:
    /**
     * @brief Default constructor.
     */
    ILSES() = default;

    /**
     * @brief Default destructor.
     */
    virtual ~ILSES() = default;

    /**
     * @brief Executes the ILS-ES algorithm.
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