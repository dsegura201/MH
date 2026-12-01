#pragma once

#include <problem.h>
#include <string>
#include <vector>

/**
 * @class PARProblem
 * @brief Problem definition for the Constrained Clustering Problem (PAR).
 *
 * This class stores the dataset, the constraint matrix, and all the
 * methods required to evaluate and manipulate solutions for the PAR.
 *
 * A solution is represented as a vector of integers, where each position
 * indicates the cluster assigned to the corresponding instance.
 */
class PARProblem : public Problem<int>
{
private:
    /**
     * @brief Dataset instances.
     *
     * Each row represents one instance and each column one feature.
     */
    std::vector<std::vector<double>> data;

    /**
     * @brief Constraint matrix.
     *
     * Values are:
     * -  1 : Must-Link
     * - -1 : Cannot-Link
     * -  0 : No constraint
     */
    std::vector<std::vector<int>> constraints;

    /**
     * @brief Number of instances in the dataset.
     */
    int n;

    /**
     * @brief Number of features of each instance.
     */
    int d;

    /**
     * @brief Number of clusters.
     */
    int k;

    /**
     * @brief Penalty weight for constraint violations in the fitness function.
     */
    double lambda;

    /**
     * @brief Loads the dataset from a file.
     * @param dataFile Path to the dataset file.
     */
    void loadData(const std::string &dataFile);

    /**
     * @brief Loads the constraint matrix from a file.
     * @param constraintsFile Path to the constraints file.
     */
    void loadConstraints(const std::string &constraintsFile);

    /**
     * @brief Computes the deviation term of a solution.
     *
     * The deviation is the average intra-cluster distance over all clusters.
     *
     * @param solution Clustering solution to evaluate.
     * @return Deviation value.
     */
    double deviation(const tSolution<int> &solution) const;

    /**
     * @brief Computes the infeasibility of a solution.
     *
     * Infeasibility is the number of violated Must-Link and Cannot-Link constraints.
     *
     * @param solution Clustering solution to evaluate.
     * @return Number of violated constraints.
     */
    int infeasibility(const tSolution<int> &solution) const;

    /**
     * @brief Computes the lambda parameter of the problem.
     *
     * Lambda is calculated as:
     * max_distance_between_instances / number_of_constraints
     *
     * @return Lambda value.
     */
    double computeLambda() const;

public:
    /**
     * @brief Constructs a PAR problem from a dataset and a constraint file.
     * @param dataFile Path to the dataset file.
     * @param constraintsFile Path to the constraints file.
     * @param numClusters Number of clusters to use.
     */
    PARProblem(const std::string &dataFile,
               const std::string &constraintsFile,
               int numClusters);

    /**
     * @brief Computes the Euclidean distance between two feature vectors.
     * @param a First vector.
     * @param b Second vector.
     * @return Euclidean distance between a and b.
     */
    double euclideanDistance(const std::vector<double> &a,
                             const std::vector<double> &b) const;

    /**
     * @brief Computes the centroid of a given cluster in a solution.
     * @param solution Current clustering solution.
     * @param cluster Cluster identifier.
     * @return Centroid of the specified cluster.
     */
    std::vector<double> computeCentroid(const tSolution<int> &solution,
                                        int cluster) const;

    /**
     * @brief Computes the fitness of a solution.
     *
     * The fitness is defined as:
     * deviation(solution) + lambda * infeasibility(solution)
     *
     * @param solution Solution to evaluate.
     * @return Fitness value.
     */
    virtual tFitness fitness(const tSolution<int> &solution) override;

    /**
     * @brief Creates a random valid solution.
     * @return A newly generated solution.
     */
    virtual tSolution<int> createSolution() override;

    /**
     * @brief Returns the number of decision variables in a solution.
     * @return Solution size.
     */
    virtual size_t getSolutionSize() override;

    /**
     * @brief Returns the valid domain range for each solution position.
     * @return A pair containing the minimum and maximum cluster values.
     */
    virtual std::pair<int, int> getSolutionDomainRange() override;

    /**
     * @brief Checks whether a solution is valid.
     *
     * A valid solution must:
     * - have the correct size,
     * - assign each instance to a cluster in the valid range,
     * - leave no cluster empty.
     *
     * @param solution Solution to validate.
     * @return True if the solution is valid, false otherwise.
     */
    virtual bool isValid(const tSolution<int> &solution) override;

    /**
     * @brief Repairs an invalid solution.
     *
     * This method ensures that:
     * - the solution has the correct size,
     * - all cluster values are within range,
     * - no cluster remains empty.
     *
     * @param solution Solution to repair.
     */
    virtual void fix(tSolution<int> &solution) override;

    /**
     * @brief Returns the deviation value of a solution.
     * @param solution Solution to evaluate.
     * @return Deviation value.
     */
    double getDeviation(const tSolution<int> &solution) const;

    /**
     * @brief Returns the infeasibility value of a solution.
     * @param solution Solution to evaluate.
     * @return Number of violated constraints.
     */
    int getInfeasibility(const tSolution<int> &solution) const;

    /**
     * @brief Returns the number of instances assigned to each cluster.
     * @param solution Solution to analyze.
     * @return Vector containing cluster sizes.
     */
    std::vector<int> getClusterSizes(const tSolution<int> &solution) const;

    /**
     * @brief Returns the number of instances in the dataset.
     * @return Number of instances.
     */
    int getNumInstances() const;

    /**
     * @brief Returns the number of features per instance.
     * @return Number of dimensions.
     */
    int getNumDimensions() const;

    /**
     * @brief Returns the number of clusters.
     * @return Number of clusters.
     */
    int getNumClusters() const;

    /**
     * @brief Returns the lambda parameter used in the fitness function.
     * @return Lambda value.
     */
    double getLambda() const;

    /**
     * @brief Returns a dataset instance by index.
     * @param i Instance index.
     * @return Constant reference to the selected instance.
     */
    const std::vector<double> &getInstance(int i) const;

    /**
     * @brief Computes the number of constraint violations if instance i
     * is assigned to cluster c without modifying the solution.
     *
     * This method is useful for constructive and greedy algorithms.
     *
     * @param sol Current partial or complete solution.
     * @param i Index of the instance to assign.
     * @param c Candidate cluster.
     * @return Number of constraint violations caused by this assignment.
     */
    int infeasibilityIfAssigned(const tSolution<int> &sol, int i, int c) const;
};