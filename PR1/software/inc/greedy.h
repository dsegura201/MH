#pragma once
#include <mh.h>

using namespace std;

/**
 * Implementation of the Greedy COPKM algorithm for the PAR problem.
 *
 * @see MH
 * @see Problem
 */
using MHInt = MH<int>;
using ProblemInt = Problem<int>;
using ResultMHInt = ResultMH<int>;

class GreedySearch : public MHInt
{

public:
  GreedySearch() : MH() {}
  virtual ~GreedySearch() {}

  /**
   * Builds a solution using a greedy constructive approach (COPKM).
   *
   * @param problem The problem to be optimized
   * @param maxevals Not used (kept for interface compatibility)
   * @return A pair containing the constructed solution and its fitness
   */
  virtual ResultMHInt optimize(ProblemInt &problem, int maxevals) override;
};