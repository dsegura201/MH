#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include "parproblem.h"
#include "greedy.h"
#include "randomsearch.h"
#include "localsearch.h"
#include "util.h"
#include "agg.h"
#include "age.h"
#include "amall.h"
#include "amrand.h"
#include "ambest.h"
#include "simulatedannealing.h"
#include "bmb.h"
#include "ilsbl.h"
#include "ilses.h"

using namespace std;
using Clock = std::chrono::high_resolution_clock;

/**
 * @brief Runs a metaheuristic algorithm on a given problem and prints the results.
 *
 * @param name Name of the algorithm being tested (e.g., "Random", "Greedy", "LocalSearch").
 * @param problem The PARProblem instance to solve.
 * @param alg The metaheuristic algorithm to execute.
 * @param maxevals Maximum number of evaluations allowed for the algorithm.
 * @param base_seed Base seed used to generate consecutive seeds for multiple runs.
 */
void runAlgorithm(const string &name, PARProblem &problem,
                  MH<int> &alg, int maxevals, int base_seed)
{
    vector<int> seeds;

    // Generate 10 consecutive seeds starting from base_seed
    for (int i = 0; i < 10; i++)
        seeds.push_back(base_seed + i);

    double fitness_sum = 0;
    double deviation_sum = 0;
    double infeas_sum = 0;
    double eval_sum = 0;
    double time_sum = 0;

    cout << "---- " << name << " ----" << endl;

    for (int i = 0; i < seeds.size(); i++)
    {
        int s = seeds[i];
        Random::seed(s);

        // Start measuring execution time for this run
        auto t1 = Clock::now();

        auto result = alg.optimize(problem, maxevals);

        // cout << "Solution: ";
        // for (int x : result.solution)
        //     cout << x << " ";
        // cout << endl;

        // End measuring execution time for this run

        auto t2 = Clock::now();

        double elapsed = chrono::duration<double>(t2 - t1).count();

        double fitness = result.fitness;
        double deviation = problem.getDeviation(result.solution);
        int infeas = problem.getInfeasibility(result.solution);
        int evals = result.evaluations;

        cout << "Run " << i + 1
             << " (seed=" << s << ")"
             << " | Fit: " << fitness
             << " | Dist: " << deviation
             << " | Inf: " << infeas
             << " | Eval: " << evals
             << " | Time: " << elapsed
             << endl;

        fitness_sum += fitness;
        deviation_sum += deviation;
        infeas_sum += infeas;
        eval_sum += evals;
        time_sum += elapsed;
    }

    cout << endl
         << "MEAN " << name << endl;
    cout << "Fit: " << fitness_sum / 10 << endl;
    cout << "Dist: " << deviation_sum / 10 << endl;
    cout << "Inf: " << infeas_sum / 10 << endl;
    cout << "Eval: " << eval_sum / 10 << endl;
    cout << "Time: " << time_sum / 10 << " s" << endl;
    cout << endl;
}

/**
 * @brief Runs a test case using the Random, Greedy, and Local Search algorithms.
 *
 * @param title Descriptive title of the test case (e.g., "Zoo 15%").
 * @param dataFile Path to the dataset file.
 * @param constFile Path to the constraints file.
 * @param k Number of clusters in the problem.
 * @param maxevals Maximum number of evaluations for each algorithm.
 * @param base_seed Base seed used to generate consecutive seeds (10 runs).
 */
void runCase(const string &title, const string &dataFile,
             const string &constFile, int k,
             int maxevals, int base_seed)
{
    PARProblem problem(dataFile, constFile, k);

    RandomSearch randomAlg;
    GreedySearch greedyAlg;
    LocalSearch localAlg;

    Agg agg_un(UNIFORM, 50, 3, 0.8, 0.1);
    Agg agg_sf(SEGMENT, 50, 3, 0.8, 0.1);

    Age age_un(UNIFORM, 50, 3, 1.0, 0.1);
    Age age_sf(SEGMENT, 50, 3, 1.0, 0.1);

    AmAll am_all(SEGMENT, 50, 3, 0.8, 0.1);
    AmRand am_rand(SEGMENT, 50, 3, 0.8, 0.1);
    AmBest am_best(SEGMENT, 50, 3, 0.8, 0.1);

    SimulatedAnnealing esAlg;
    BasicMultiStart bmbAlg;

    ILSBL ilsAlg;
    ILSES ilsesAlg;

    cout << "========================================" << endl;
    cout << title << endl;
    cout << "Data file: " << dataFile << endl;
    cout << "Constraints file: " << constFile << endl;
    cout << "Base seed: " << base_seed << endl;
    cout << "========================================" << endl;

    // runAlgorithm("Random", problem, randomAlg, maxevals, base_seed);
    // runAlgorithm("Greedy", problem, greedyAlg, maxevals, base_seed);
    // runAlgorithm("LocalSearch", problem, localAlg, maxevals, base_seed);

    // runAlgorithm("AGG-UN", problem, agg_un, maxevals, base_seed);
    // runAlgorithm("AGG-SF", problem, agg_sf, maxevals, base_seed);

    // runAlgorithm("AGE-UN", problem, age_un, maxevals, base_seed);
    // runAlgorithm("AGE-SF", problem, age_sf, maxevals, base_seed);

    // runAlgorithm("AM-All", problem, am_all, maxevals, base_seed);
    // runAlgorithm("AM-Rand", problem, am_rand, maxevals, base_seed);
    // runAlgorithm("AM-Best", problem, am_best, maxevals, base_seed);

    runAlgorithm("ES", problem, esAlg, maxevals, base_seed);
    runAlgorithm("BMB", problem, bmbAlg, maxevals, base_seed);

    runAlgorithm("ILS-BL", problem, ilsAlg, maxevals, base_seed);
    runAlgorithm("ILS-ES", problem, ilsesAlg, maxevals, base_seed);
}

int main(int argc, char *argv[])
{

    // Start measuring total execution time
    // auto start_time = Clock::now();

    int maxevals = 100000;
    int base_seed = 42; // Default seed

    // Use message
    // cout << "Program usage:" << endl;
    // cout << "./program [maxevals] [seed]" << endl;
    // cout << "Example: ./program 100000 42" << endl;
    // cout << "If no arguments are passed, uses maxevals=100000 and seed=42" << endl;
    // cout << endl;

    // Read arguments
    if (argc > 1)
        maxevals = atoi(argv[1]);
    if (argc > 2)
        base_seed = atoi(argv[2]);

    cout << "Max evaluations: " << maxevals << endl;
    cout << "Base seed: " << base_seed << endl
         << endl;

    // Run cases
    runCase("Zoo 15%", "datos/zoo_set.dat", "datos/zoo_set_const_15.dat", 7, maxevals, base_seed);
    runCase("Zoo 30%", "datos/zoo_set.dat", "datos/zoo_set_const_30.dat", 7, maxevals, base_seed);

    runCase("Glass 15%", "datos/glass_set.dat", "datos/glass_set_const_15.dat", 7, maxevals, base_seed);
    runCase("Glass 30%", "datos/glass_set.dat", "datos/glass_set_const_30.dat", 7, maxevals, base_seed);

    runCase("Bupa 15%", "datos/bupa_set.dat", "datos/bupa_set_const_15.dat", 16, maxevals, base_seed);
    runCase("Bupa 30%", "datos/bupa_set.dat", "datos/bupa_set_const_30.dat", 16, maxevals, base_seed);

    // End measuring total execution time
    // auto end_time = Clock::now();
    // double total_elapsed = chrono::duration<double>(end_time - start_time).count();

    // cout << "Total execution time: " << total_elapsed << " s" << endl;

    return 0;
}