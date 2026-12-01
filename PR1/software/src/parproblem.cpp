#include "parproblem.h"
#include <fstream>
#include <sstream>
#include <cmath>
#include <iostream>

using namespace std;

// ---------------------------
// Constructor
// ---------------------------
PARProblem::PARProblem(const string &dataFile,
                       const string &constraintsFile,
                       int numClusters)
{

    // Save the number of clusters
    k = numClusters;

    // Load data and constraints
    loadData(dataFile);
    loadConstraints(constraintsFile);

    // Set n and d
    n = data.size();
    d = (n > 0 ? data[0].size() : 0);

    // Compute lambda
    lambda = computeLambda();
}

// ---------------------------
// Load data from file
// ---------------------------
void PARProblem::loadData(const string &dataFile)
{
    ifstream file(dataFile);

    if (!file.is_open())
    {
        throw runtime_error("Error: Unable to open file " + dataFile);
    }

    data.clear();

    string line;

    while (getline(file, line))
    {
        if (line.empty())
            continue;

        stringstream ss(line);
        string value;
        vector<double> row;

        while (getline(ss, value, ','))
        {
            row.push_back(stod(value));
        }

        data.push_back(row);
    }

    file.close();
}

// ---------------------------
// Load constraints from file
// ---------------------------
void PARProblem::loadConstraints(const string &constraintsFile)
{
    ifstream file(constraintsFile);

    if (!file.is_open())
    {
        throw runtime_error("Error: Unable to open file " + constraintsFile);
    }

    constraints.clear();

    string line;

    while (getline(file, line))
    {
        if (line.empty())
            continue;

        stringstream ss(line);
        string value;
        vector<int> row;

        while (getline(ss, value, ','))
        {
            row.push_back(stoi(value));
        }

        constraints.push_back(row);
    }

    file.close();

    if (constraints.size() != data.size())
    {
        throw runtime_error("Error: Number of constraint rows does not match number of data instances.");
    }
}

// ---------------------------
// Euclidean distance between two points
// ---------------------------
double PARProblem::euclideanDistance(const vector<double> &a,
                                     const vector<double> &b) const
{

    double sum = 0.0;

    for (int i = 0; i < a.size(); i++)
    {
        double diff = a[i] - b[i];
        sum += diff * diff;
    }

    return sqrt(sum);
}

// ---------------------------
// Compute centroid of a cluster
// ---------------------------
vector<double> PARProblem::computeCentroid(const tSolution<int> &solution,
                                           int cluster) const
{
    vector<double> centroid(d, 0.0);
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        // Only consider points in the specified cluster
        if (solution[i] == cluster)
        {
            count++;

            // Add the point's coordinates to the centroid sum
            for (int j = 0; j < d; j++)
            {
                centroid[j] += data[i][j];
            }
        }
    }

    // Avoid division by zero (empty cluster)
    if (count == 0)
    {
        return centroid; // zero vector
    }

    for (int j = 0; j < d; j++)
    {
        centroid[j] /= count;
    }

    return centroid;
}

// ---------------------------
// Compute deviation (average distance to centroid) of a solution
// ---------------------------
double PARProblem::deviation(const tSolution<int> &solution) const
{
    double total = 0.0;

    for (int c = 0; c < k; c++)
    {
        vector<double> centroid = computeCentroid(solution, c);

        double cluster_sum = 0.0;
        int count = 0;

        for (int i = 0; i < n; i++)
        {
            // Only consider points in cluster c
            if (solution[i] == c)
            {
                // Distance to centroid
                cluster_sum += euclideanDistance(data[i], centroid);
                count++;
            }
        }

        // Void cluster, penalize with infinity
        if (count == 0)
        {
            // This should not happen if isValid and fix work correctly, but just in case
            return numeric_limits<double>::infinity();
        }

        // Average distance for this cluster
        total += (cluster_sum / count);
    }

    return total / k;
}

// ---------------------------
// Compute violated constraints
// ---------------------------
int PARProblem::infeasibility(const tSolution<int> &solution) const
{
    // Count the number of violated constraints
    int violations = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            int r = constraints[i][j];

            // r = 1 means Must-Link, r = -1 means Cannot-Link, r = 0 means no constraint
            // Check if the constraint is violated
            if (r == 1 && solution[i] != solution[j])
                violations++;

            // Check if the constraint is violated
            if (r == -1 && solution[i] == solution[j])
                violations++;
        }
    }

    return violations;
}

// ---------------------------
// Compute lambda
// ---------------------------
double PARProblem::computeLambda() const
{
    double maxdist = 0.0;

    // Compute the maximum distance between any two points in the dataset
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            double dist = euclideanDistance(data[i], data[j]);

            // Update maxdist if this distance is greater
            if (dist > maxdist)
                maxdist = dist;
        }
    }

    int R = 0;

    // Count the number of constraints
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            // Only count non-zero constraints
            if (constraints[i][j] != 0)
                R++;
        }
    }

    // Avoid division by zero (no constraints)
    if (R == 0)
        return 0.0;

    return maxdist / R;
}

// ---------------------------
// Compute fitness of a solution
// ---------------------------
tFitness PARProblem::fitness(const tSolution<int> &solution)
{
    // If the solution is not valid, return infinity to penalize it
    if (!isValid(solution))
        return std::numeric_limits<tFitness>::infinity();

    // Otherwise, compute the fitness as deviation + lambda * infeasibility
    double dev = deviation(solution);
    int inf = infeasibility(solution);

    return dev + lambda * inf;
}

// ---------------------------
// Get deviation of a solution
// ---------------------------
double PARProblem::getDeviation(const tSolution<int> &solution) const
{
    return deviation(solution);
}

// ---------------------------
// Get infeasibility of a solution
// ---------------------------
int PARProblem::getInfeasibility(const tSolution<int> &solution) const
{
    return infeasibility(solution);
}

// ---------------------------
// Get cluster sizes of a solution
// ---------------------------
vector<int> PARProblem::getClusterSizes(const tSolution<int> &solution) const
{
    // Count the number of instances in each cluster
    vector<int> counts(k, 0);

    // Count the number of instances in each cluster
    for (int i = 0; i < n; i++)
    {
        // Get the cluster assigned to instance i
        int c = solution[i];

        // Only count valid cluster assignments
        if (c >= 0 && c < k)
        {
            counts[c]++;
        }
    }

    return counts;
}

// ---------------------------
// Create a random solution
// ---------------------------
tSolution<int> PARProblem::createSolution()
{
    tSolution<int> sol(n);

    // Securely assign at least one instance to each cluster
    for (int c = 0; c < k; c++)
    {
        sol[c] = c;
    }

    // Fill the rest randomly
    for (int i = k; i < n; i++)
    {
        sol[i] = Random::get(0, k - 1);
    }

    // Shuffle
    Random::shuffle(sol);

    return sol;
}

// ---------------------------
// Get the size of the solution
// ---------------------------
size_t PARProblem::getSolutionSize()
{
    return n;
}

// ---------------------------
// Get the solution domain range
// ---------------------------
pair<int, int> PARProblem::getSolutionDomainRange()
{
    return {0, k - 1};
}

// ---------------------------
// Validate a solution
// ---------------------------
bool PARProblem::isValid(const tSolution<int> &solution)
{
    // 1. Correct size
    if (solution.size() != n)
        return false;

    vector<int> count(k, 0);

    // 2. Values in range and count cluster assignments
    for (auto c : solution)
    {
        if (c < 0 || c >= k)
            return false;

        count[c]++;
    }

    // 3. No empty clusters
    for (auto v : count)
        if (v == 0)
            return false;

    return true;
}

// ---------------------------
// Fix a solution
// ---------------------------
void PARProblem::fix(tSolution<int> &solution)
{
    // 1. Adjust size if necessary
    if (solution.size() != n)
    {
        solution.resize(n, 0);
    }

    // 2. Correct out-of-range values
    for (int i = 0; i < n; i++)
    {
        if (solution[i] < 0 || solution[i] >= k)
        {
            solution[i] = Random::get(0, k - 1);
        }
    }

    // 3. Count elements per cluster
    vector<int> counts(k, 0);
    for (int c : solution)
    {
        counts[c]++;
    }

    // 4. Detect empty clusters and fill them
    // For each empty cluster, find a cluster with more than one element
    // and move one instance to the empty cluster
    // This ensures that we end up with a valid solution with no empty clusters
    for (int emptyCluster = 0; emptyCluster < k; emptyCluster++)
    {
        if (counts[emptyCluster] == 0)
        {
            // Find a cluster with more than one element to move one
            for (int i = 0; i < n; i++)
            {
                int oldCluster = solution[i];

                if (counts[oldCluster] > 1)
                {
                    solution[i] = emptyCluster;
                    counts[oldCluster]--;
                    counts[emptyCluster]++;
                    break;
                }
            }
        }
    }
}

// ---------------------------
// Getters
// ---------------------------
int PARProblem::getNumInstances() const { return n; }

int PARProblem::getNumDimensions() const { return d; }

int PARProblem::getNumClusters() const { return k; }

double PARProblem::getLambda() const { return lambda; }

const vector<double> &PARProblem::getInstance(int i) const
{
    return data[i];
}

// ---------------------------
// Computes the number of constraint violations if instance i is
// assigned to cluster c (without modifying the solution)
// ---------------------------
int PARProblem::infeasibilityIfAssigned(const tSolution<int> &sol, int i, int c) const
{
    int violations = 0;

    for (int j = 0; j < n; j++)
    {
        // Skip self-comparison
        if (j == i)
            continue;

        // Skip instances not yet assigned
        if (sol[j] == -1)
            continue;

        int r = constraints[i][j];

        // Must-Link violation: i and j should be in the same cluster
        if (r == 1 && c != sol[j])
            violations++;

        // Cannot-Link violation: i and j should be in different clusters
        else if (r == -1 && c == sol[j])
            violations++;
    }

    return violations;
}