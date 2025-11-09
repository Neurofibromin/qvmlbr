/**
 * @file Simplex.h
 * @brief Defines the SimplexSolver class for solving linear programming problems.
 */

#ifndef QVMLBR_SIMPLEX_H
#define QVMLBR_SIMPLEX_H

#include "Matrix.h"
#include "Vector.h"
#include "Exceptions.h"
#include "Pair.h"
#include <iostream>
#include <vector>
#include <numeric>
#include <limits>
#include <optional>
#include <algorithm>

/**
 * @brief A template class for solving linear programming problems using the two-phase simplex method.
 * @tparam T The underlying numeric type (e.g., double, int, or a custom Fraction class).
 */
template <typename T>
class SimplexSolver {
public:
    /**
     * @brief Solves a linear programming problem using the two-phase simplex method.
     *
     * The problem is given in the standard form:
     * maximize c^T x
     * subject to Ax <= b, x >= 0
     *
     * This method handles cases where initial basic feasible solutions are not readily available.
     *
     * @param objective_coeffs A vector of coefficients for the objective function (c).
     * @param constraint_coeffs A matrix of coefficients for the constraints (A). Each row represents a constraint.
     * @param rhs A vector of the right-hand side values for the constraints (b).
     * @return A std::variant that can hold either:
     * - `std::optional<Vector<Fraction<T>>>`: An optional containing the optimal solution vector if a feasible solution exists.
     * The optional will be empty if no feasible solution is found.
     * - `Vector<Fraction<T>>`: A direction vector indicating that the problem is unbounded.
     * @throws std::invalid_argument If the dimensions of the input vectors and matrix are inconsistent.
     */
    std::variant<std::optional<Vector<Fraction<T>>>, Vector<Fraction<T>>> solve(
            const Vector<Fraction<T>>& objective_coeffs,
            const Matrix<Fraction<T>>& constraint_coeffs,
            const Vector<Fraction<T>>& rhs
    );

private:
    /**
     * @brief Structure to hold the results of the Phase 1 simplex method.
     */
    struct Phase1Result {
        /** @brief The tableau after Phase 1. */
        Matrix<Fraction<T>> tableau;
        /** @brief Indices of the basic variables in the Phase 1 tableau. */
        Vector<int> basic_vars;
        /** @brief Indices of the original variables in the Phase 1 tableau. */
        Vector<int> original_var_indices;
        /** @brief Indices of the slack and surplus variables in the Phase 1 tableau. */
        Vector<int> slack_surplus_var_indices;
        /** @brief Indices of the artificial variables in the Phase 1 tableau. */
        Vector<int> artificial_var_indices;
        /** @brief Flag indicating whether a feasible solution was found in Phase 1. */
        bool feasible{};
    };

    /**
     * @brief Runs the Phase 1 of the two-phase simplex method.
     *
     * This phase introduces artificial variables to find an initial basic feasible solution
     * if one is not immediately apparent. The goal is to minimize the sum of the artificial variables.
     *
     * @param constraint_coeffs The constraint coefficients matrix (A).
     * @param rhs The right-hand side vector (b).
     * @return A Phase1Result structure containing the tableau, basic variables, and feasibility status.
     */
    Phase1Result run_phase1(
            const Matrix<Fraction<T>>& constraint_coeffs,
            const Vector<Fraction<T>>& rhs
    );

    /**
     * @brief Runs the Phase 2 of the two-phase simplex method.
     *
     * This phase starts with the basic feasible solution found in Phase 1 (if any) and optimizes
     * the original objective function.
     *
     * @param phase1_result The result from the Phase 1 execution.
     * @param original_objective_coeffs The coefficients of the original objective function.
     * @param num_original_vars The number of original variables in the problem.
     * @return A std::variant containing the optimal solution vector or an indication of unboundedness.
     */
    std::variant<std::optional<Vector<Fraction<T>>>, Vector<Fraction<T>>> run_phase2(
            Phase1Result phase1_result,
            const Vector<Fraction<T>>& original_objective_coeffs,
            int num_original_vars
    );

    /**
     * @brief Finds the index of the entering variable for the next pivot operation.
     *
     * In Phase 1, it selects the variable with the most negative coefficient in the objective row.
     * In Phase 2, it selects the variable with the most positive coefficient in the objective row.
     *
     * @param tableau The current simplex tableau.
     * @param phase The current phase of the simplex method (1 or 2).
     * @return The index of the entering variable, or -1 if no entering variable can improve the objective.
     */
    int find_entering_variable(const Matrix<Fraction<T>>& tableau, int phase) const{
        int objective_row_index = tableau.Height() - 1;
        int num_cols = tableau.Width() - 1;
        int entering_var = -1;
        Fraction<T> best_coeff(0);

        if (phase == 1) {
            for (std::size_t j = 0; j < num_cols; ++j) {
                if (tableau[objective_row_index, j] < best_coeff) {
                    best_coeff = tableau[objective_row_index, j];
                    entering_var = j;
                }
            }
        } else if (phase == 2) {
            for (std::size_t j = 0; j < num_cols; ++j) {
                if (tableau[objective_row_index, j] > best_coeff) {
                    best_coeff = tableau[objective_row_index, j];
                    entering_var = j;
                }
            }
        }
        return entering_var;
    }
    /**
     * @brief Finds the index of the leaving variable for the next pivot operation.
     *
     * It calculates the ratio of the right-hand side values to the positive coefficients
     * in the entering variable's column and selects the row with the minimum non-negative ratio.
     *
     * @param tableau The current simplex tableau.
     * @param entering_var_index The index of the entering variable.
     * @return A pair containing:
     * - `std::optional<int>`: The index of the leaving variable, or `std::nullopt` if the problem is unbounded.
     * - `int`: The index of the entering variable if the problem is unbounded (for reporting).
     */
    [[nodiscard]] std::pair<std::optional<int>, int> find_leaving_variable(const Matrix<Fraction<T>>& tableau, int entering_var_index) const{
        int num_rows = tableau.Height() - 1;
        int num_cols = tableau.Width();
        int leaving_var_index = -1;
        Fraction<T> min_ratio(std::numeric_limits<T>::max());
        bool found_candidate = false;

        for (std::size_t i = 0; i < num_rows; ++i) {
            if (tableau[i, entering_var_index] > Fraction<T>(0)) {
                Fraction<T> ratio = tableau[i, num_cols - 1] / tableau[i, entering_var_index];
                if (ratio >= Fraction<T>(0)) {
                    if (!found_candidate || ratio < min_ratio) {
                        min_ratio = ratio;
                        leaving_var_index = i;
                        found_candidate = true;
                    }
                }
            }
        }

        if (found_candidate) {
            return {leaving_var_index, -1};
        }
        return {std::nullopt, entering_var_index}; // Unbounded problem, return entering variable index
    }
/**
 * @brief Performs a pivot operation on the simplex tableau.
 *
 * This involves dividing the pivot row by the pivot element and then using row operations
 * to make all other elements in the pivot column zero.
 *
 * @param tableau The simplex tableau to modify (passed by reference).
 * @param basic_vars The vector of basic variable indices (passed by reference).
 * @param entering_var_index The index of the entering variable (pivot column).
 * @param leaving_var_index The index of the leaving variable (pivot row).
 */
    void pivot(Matrix<Fraction<T>>& tableau, Vector<int>& basic_vars, int entering_var_index, int leaving_var_index){
        int num_cols = tableau.Width();
        Fraction<T> pivot_element = tableau[leaving_var_index, entering_var_index];

        // Divide the pivot row by the pivot element
        for (std::size_t j = 0; j < num_cols; ++j) {
            tableau[leaving_var_index, j] /= pivot_element;
        }

        // Update other rows
        int num_rows = tableau.Height();
        for (std::size_t i = 0; i < num_rows; ++i) {
            if (i != leaving_var_index) {
                Fraction<T> factor = tableau[i, entering_var_index];
                for (std::size_t j = 0; j < num_cols; ++j) {
                    tableau[i, j] -= factor * tableau[leaving_var_index, j];
                }
            }
        }

        // Update the basic variable
        basic_vars[leaving_var_index] = entering_var_index;
    }
/**
 * @brief Checks if the current simplex tableau represents an optimal solution.
 *
 * In Phase 1, optimality is reached when all coefficients in the objective row are non-negative.
 * In Phase 2, optimality is reached when all coefficients in the objective row are non-positive (for maximization).
 *
 * @param tableau The current simplex tableau.
 * @param phase The current phase of the simplex method (1 or 2).
 * @return True if the current solution is optimal, false otherwise.
 */
    [[nodiscard]] bool is_optimal(const Matrix<Fraction<T>>& tableau, int phase) const{
        int objective_row_index = tableau.Height() - 1;
        int num_cols = tableau.Width() - 1;

        for (std::size_t j = 0; j < num_cols; ++j) {
            if (phase == 1) {
                if (tableau[objective_row_index, j] < Fraction<T>(0)) {
                    return false;
                }
            } else if (phase == 2) {
                if (tableau[objective_row_index, j] > Fraction<T>(0)) {
                    return false;
                }
            }
        }
        return true;
    }
/**
 * @brief Prints the current simplex tableau and the basic variables (for debugging).
 *
 * @param tableau The current simplex tableau.
 * @param basic_vars The vector of basic variable indices.
 */
    void print_tableau(const Matrix<Fraction<T>>& tableau, const Vector<int>& basic_vars) const{
        std::cout << "Tableau:" << std::endl;
        for (const auto& row : tableau) {
            for (const auto& cell : row) {
                std::cout << cell << "\t";
            }
            std::cout << std::endl;
        }
        std::cout << "Basic Variables: ";
        for (int var_index : basic_vars) {
            std::cout << var_index << " ";
        }
        std::cout << std::endl;
    }
};

template <typename T>
typename SimplexSolver<T>::Phase1Result SimplexSolver<T>::run_phase1(
        const Matrix<Fraction<T>>& constraint_coeffs,
        const Vector<Fraction<T>>& rhs) {
    int num_constraints = constraint_coeffs.Height();
    int num_original_vars = constraint_coeffs.Width();
    int num_artificial_vars = constraint_coeffs.Height();
    Vector<int> artificial_var_indices_local;
    int num_slack_surplus = 0;
    int num_vars = num_original_vars + num_slack_surplus + num_artificial_vars;
    Matrix<Fraction<T>> tableau(num_constraints + 1, num_vars + 1);
    tableau.fill(0);
    Vector<int> basic_vars(num_constraints, 0);
    Vector<int> original_var_indices(num_original_vars, 0);
    std::iota(original_var_indices.begin(), original_var_indices.end(), 0);
    Vector<int> slack_surplus_var_indices;
    Vector<int> artificial_var_indices;

    int current_col = 0;
    // Original variables
    for (std::size_t i = 0; i < num_constraints; ++i) {
        for (std::size_t j = 0; j < num_original_vars; ++j) {
            tableau[i, j] = constraint_coeffs[i, j];
        }
    }
    current_col = num_original_vars;

    // Slack, surplus, and artificial variables
    for (std::size_t i = 0; i < num_constraints; ++i) {
        tableau[i, current_col] = Fraction<T>(1);  // Artificial variable
        basic_vars[i] = current_col;
        artificial_var_indices.push_back(current_col);
        artificial_var_indices_local.push_back(current_col);
        current_col++;
        tableau[i, num_vars] = rhs[i];
    }

    // Construct the Phase 1 objective row (minimize sum of artificial variables)
    for (int j = 0; j < num_vars; ++j) {
        for (int i = 0; i < num_constraints; ++i) {
            if (std::find(artificial_var_indices_local.begin(), artificial_var_indices_local.end(), basic_vars[i]) != artificial_var_indices_local.end()) {
                tableau[num_constraints, j] -= tableau[i, j];
            }
        }
    }
    Fraction<T> objective_rhs(0);
    for (std::size_t i = 0; i < num_constraints; ++i) {
        if (std::find(artificial_var_indices_local.begin(), artificial_var_indices_local.end(), basic_vars[i]) != artificial_var_indices_local.end()) {
            objective_rhs -= tableau[i, num_vars];
        }
    }
    tableau[num_constraints, num_vars] = objective_rhs;

    // Run Phase 1
    int phase = 1;
    while (!is_optimal(tableau, phase)) {
        int entering_var = find_entering_variable(tableau, phase);
        if (entering_var == -1) break;

        std::pair<std::optional<int>, int> leaving_var_result = find_leaving_variable(tableau, entering_var);
        if (!leaving_var_result.first.has_value()) {
            return {tableau, basic_vars, original_var_indices, slack_surplus_var_indices, artificial_var_indices, false}; // Infeasible
        }
        int leaving_var_index = leaving_var_result.first.value();
        pivot(tableau, basic_vars, entering_var, leaving_var_index);
    }

    // Check if the optimal value of the Phase 1 objective is zero
    if (tableau[num_constraints, num_vars] > Fraction<T>(std::numeric_limits<T>::epsilon())) {
        return {tableau, basic_vars, original_var_indices, slack_surplus_var_indices, artificial_var_indices, false}; // Infeasible
    }

    return {tableau, basic_vars, original_var_indices, slack_surplus_var_indices, artificial_var_indices, true};
}

template <typename T>
std::variant<std::optional<Vector<Fraction<T>>>, Vector<Fraction<T>>> SimplexSolver<T>::run_phase2(
        typename SimplexSolver<T>::Phase1Result phase1_result,
        const Vector<Fraction<T>>& original_objective_coeffs,
        int num_original_vars
) {
    if (!phase1_result.feasible) {
        return std::nullopt;
    }

    Matrix<Fraction<T>> tableau_phase1 = phase1_result.tableau;
    Vector<int> basic_vars_phase1 = phase1_result.basic_vars;
    Vector<int> original_indices = phase1_result.original_var_indices;
    Vector<int> slack_surplus_indices = phase1_result.slack_surplus_var_indices;
    Vector<int> artificial_indices = phase1_result.artificial_var_indices;

    int num_constraints = tableau_phase1.Height() - 1;
    int num_vars_phase1 = tableau_phase1.Width() - 1;
    int num_slack_surplus = phase1_result.slack_surplus_var_indices.len();
    int num_vars_phase2 = num_original_vars + num_slack_surplus;

    Vector<int> phase2_column_map;
    for (int i = 0; i < num_original_vars; ++i) phase2_column_map.push_back(i);
    for (int index : phase1_result.slack_surplus_var_indices) phase2_column_map.push_back(index);
    std::sort(phase2_column_map.begin(), phase2_column_map.end());

    Matrix<Fraction<T>> tableau_phase2(num_constraints + 1, num_vars_phase2 + 1);
    tableau_phase2.fill(0);
    Vector<int> basic_vars_phase2(num_constraints,0);

    Vector<int> phase1_relevant_cols;
    for (int col_index : phase2_column_map) {
        phase1_relevant_cols.push_back(col_index);
    }
    phase1_relevant_cols.push_back(num_vars_phase1); // RHS column

    for (std::size_t i = 0; i < num_constraints; ++i) {
        int phase2_col = 0;
        for (std::size_t j = 0; j < num_vars_phase1; ++j) {
            bool is_relevant = false;
            for (int relevant_col : phase1_relevant_cols) {
                if (j == relevant_col && j < num_vars_phase1) {
                    is_relevant = true;
                    break;
                }
            }
            if (is_relevant && phase2_col < num_vars_phase2) {
                tableau_phase2[i, phase2_col++] = tableau_phase1[i, j];
            }
        }
        tableau_phase2[i, num_vars_phase2] = tableau_phase1[i, num_vars_phase1];

        // Map basic variables
        for (std::size_t k = 0; k < phase2_column_map.len(); ++k) {
            if (basic_vars_phase1[i] == phase2_column_map[k]) {
                basic_vars_phase2[i] = k;
                break;
            }
        }
    }

    // Construct Phase 2 objective row
    for (std::size_t j = 0; j < num_vars_phase2; ++j) {
        if (j < num_original_vars) {
            tableau_phase2[num_constraints, j] = -original_objective_coeffs[j];
        } else {
            tableau_phase2[num_constraints, j] = Fraction<T>(0);
        }
    }

    // Adjust objective row
    for (std::size_t i = 0; i < num_constraints; ++i) {
        int basic_var_index = basic_vars_phase2[i];
        if (basic_var_index < num_original_vars) {
            Fraction<T> coeff = tableau_phase2[num_constraints, basic_var_index];
            if (coeff != Fraction<T>(0)) {
                for (std::size_t j = 0; j <= num_vars_phase2; ++j) {
                    tableau_phase2[num_constraints, j] -= coeff * tableau_phase2[i, j];
                }
            }
        }
    }

    // Run Phase 2
    int phase = 2;
    while (!is_optimal(tableau_phase2, phase)) {
        int entering_var = find_entering_variable(tableau_phase2, phase);
        if (entering_var == -1) break;

        std::pair<std::optional<int>, int> leaving_var_result = find_leaving_variable(tableau_phase2, entering_var);
        if (!leaving_var_result.first.has_value()) {
            // Unbounded, construct the direction vector
            int unbounded_var_index = leaving_var_result.second;
            Vector<Fraction<T>> direction(num_original_vars, Fraction<T>(0));

            if (unbounded_var_index < num_original_vars) {
                direction[unbounded_var_index] = Fraction<T>(1);
            }

            for (std::size_t i = 0; i < num_constraints; ++i) {
                if (basic_vars_phase2[i] < num_original_vars) {
                    direction[basic_vars_phase2[i]] -= tableau_phase2[i, unbounded_var_index];
                }
            }
            return direction;
        }
        int leaving_var_index = leaving_var_result.first.value();
        pivot(tableau_phase2, basic_vars_phase2, entering_var, leaving_var_index);
    }

    // Extract solution
    Vector<Fraction<T>> solution(num_original_vars, Fraction<T>(0));
    for (std::size_t i = 0; i < num_constraints; ++i) {
        if (basic_vars_phase2[i] < num_original_vars) {
            solution[basic_vars_phase2[i]] = tableau_phase2[i, num_vars_phase2];
        }
    }

    return solution;
}

template <typename T>
std::variant<std::optional<Vector<Fraction<T>>>, Vector<Fraction<T>>> SimplexSolver<T>::solve(
        const Vector<Fraction<T>>& objective_coeffs,
        const Matrix<Fraction<T>>& constraint_coeffs,
        const Vector<Fraction<T>>& rhs) {
    Phase1Result phase1_result = run_phase1(constraint_coeffs, rhs);

    if (!phase1_result.feasible) {
        std::cout << "No feasible solution exists." << std::endl;
        return std::nullopt;
    }

    return run_phase2(phase1_result, objective_coeffs, constraint_coeffs.Width());
}

#endif //QVMLBR_SIMPLEX_H
