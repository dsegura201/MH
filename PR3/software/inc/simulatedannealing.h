#ifndef SIMULATEDANNEALING_H
#define SIMULATEDANNEALING_H  

#include "mh.h"

using MHInt = MH<int>; 
using ProblemInt = Problem<int>;
using ResultMHInt = ResultMH<int>;

/**
 * @class SimulatedAnnealing
 * @brief Implementation of the Simulated Annealing (ES) metaheuristic
 * for the PAR problem.
 *
 * @see MH
 * @see Problem
 */
class SimulatedAnnealing : public MHInt
{

public:
    /**
     * @brief Default constructor.
     */
    SimulatedAnnealing() = default;

    /**
     * @brief Default destructor.
     */
    virtual ~SimulatedAnnealing() = default;

    /**
     * @brief Executes Simulated Annealing starting from
     * a randomly generated solution.
     *
     * @param problem The problem instance to optimize.
     * @param maxevals Maximum number of fitness evaluations allowed.
     *
     * @return A structure containing:
     * - the best solution found,
     * - its fitness value,
     * - and the number of evaluations performed.
     */
    virtual ResultMHInt optimize(ProblemInt &problem, int maxevals) override;

    /**
     * @brief Executes Simulated Annealing starting from
     * a given initial solution.
     *
     * This version is mainly used by hybrid algorithms such as ILS-ES.
     *
     * @param problem The problem instance to optimize.
     * @param initial_solution Initial solution from which the search starts.
     * @param maxevals Maximum number of fitness evaluations allowed.
     *
     * @return A structure containing:
     * - the best solution found, 
     * - its fitness value,
     * - and the number of evaluations performed.
     */
    ResultMHInt optimize(ProblemInt &problem,
                         const tSolution<int> &initial_solution,
                         int maxevals);

private: 
    /**
     * @brief Applies the modified Cauchy cooling scheme.
     *
     * The temperature is updated according to:
     *
     * Tk+1 = Tk / (1 + beta * Tk)
     *
     * @param temperature Current temperature.
     * @param beta Cooling coefficient.
     *
     * @return New cooled temperature.
     */
    double coolTemperature(double temperature, double beta);
};

#endif