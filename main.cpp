#include <iostream>
#include "Matrix.h"
#include "Vector.h"
#include "Import.h"
#include "Graph.h"
#include "Queue.h"
#include "Simplex.h"
#include "Stackvector.h"
#include <chrono>

//for testing
#include <cassert>
#include <iostream>
#include <type_traits>
#include <limits>
#include <cmath>
#include <ExampleMatrices.h>

int simplex_main() {
    /*
     2
     2
     40 30
     1 1 16
     3 -2 24
     * */
    std::size_t n,m;
    std::cin >> n >> m;
    Vector<Fraction<int>> objective;
    Vector<Fraction<int>> b;
    int temp;
    Matrix<Fraction<int>> A (m,n);
    for (std::size_t i = 0; i < n; ++i) {
        std::cin >> temp;
        Fraction<int> temp2 (temp);
        objective.push_back(temp2);
    }
    for (std::size_t i = 0; i < m; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            std::cin >> temp;
            Fraction<int> temp2 (temp);
            A[i,j] = temp2;
        }
        std::cin >> temp;
        Fraction<int> temp2 (temp);
        b.push_back(temp2);
    }
    std::cout << "C:" << '\n' << objective << '\n';
    std::cout << "A:" << '\n' << A << '\n';
    std::cout << "B:" << '\n' << b << '\n';

    SimplexSolver<int> solver;
    std::variant<std::optional<Vector<Fraction<int>>>, Vector<Fraction<int>>> result = solver.solve(objective, A, b);

    if (std::holds_alternative<std::optional<Vector<Fraction<int>>>>(result)) {
        if (std::get<std::optional<Vector<Fraction<int>>>>(result).has_value()) {
            std::cout << "" << std::endl;
            Vector<Fraction<int>> solution = std::get<std::optional<Vector<Fraction<int>>>>(result).value();
            for (size_t i = 0; i < solution.len(); ++i) {
                std::cout << "x" << i + 1 << " = " << solution[i] << std::endl;
            }
        } else {
            std::cout << "No optimal solution found." << std::endl;
        }
    } else if (std::holds_alternative<Vector<Fraction<int>>>(result)) {
        std::cout << "" << std::endl;
        Vector<Fraction<int>> direction = std::get<Vector<Fraction<int>>>(result);
        for (size_t i = 0; i < direction.len(); ++i) {
            std::cout << "d" << i + 1 << " = " << direction[i] << std::endl;
        }
    }
    return 0;
}

int matrix_main() {
    /*
     1 3 5
     7 9 2
     10 5 8

    Vector<int> data {1,3,5,7,9,2,10,5,8};
    Matrix<int> testing {data, 3, 3};
     */

    /*
    15   3    7    9
    4    20    0    1
    9    2    5    1
    3    6    8    2

    Vector<long> data {15, 3, 7, 9, 4, 20, 0, 1,9,2,5,1,3,6,8,2};
    Matrix<long> testing {data, 4, 4};
    */
    /*Vector<Fraction<int>> data {1,3,5,7,9,2,10,5,8};
    Matrix<Fraction<int>> testing {data, 3, 3};
    std::cout << testing.Inverse() << '\n';*/
    return 0;
}

template <typename T>
void execute_matrix_functions(const Matrix<T>& matrix) {
    auto a = matrix;
    auto b = a.Transpose();
    std::cout << "Matrix" << std::endl;
    std::cout << a << std::endl;
    std::cout << "Tranposed:" << std::endl;
    std::cout << b << std::endl;

    if constexpr (true) {
        //Row echelon form
        bool sign, singular;
        auto a_local = a;
        auto b_local = b;
        std::cout << "Row echelon form" << std::endl;
        sign = a_local.row_echelon_form(singular);
        std::cout << "Row echelon form of transposed" << std::endl;
        sign = b_local.row_echelon_form(singular);
        std::cout << a_local << std::endl;
        std::cout << b_local << std::endl;
    }

    if constexpr (true) {
        //Reduced row echelon form
        auto a_local = a;
        auto b_local = b;
        std::cout << "Reduced row echelon form" << std::endl;
        a_local.reduced_row_echelon_form();
        std::cout << a_local << std::endl;
        std::cout << "Reduced row echelon form of transposed" << std::endl;
        b_local.reduced_row_echelon_form();
        std::cout << b_local << std::endl;
    }
    if constexpr (true) {
        //Determinant & rank
        if (a.Square()) {
            auto det_a = a.Determinant();
            auto det_b = b.Determinant();
            std::cout << "Determinant of a is " << det_a << std::endl;
            std::cout << "Determinant of b is " << det_b << std::endl;
            if (det_a != 0) {
                auto a_inv = a.Inverse();
                std::cout << "Inverse of a is " << a_inv << std::endl;
                std::cout << a_inv << std::endl;
            }
            if (det_b != 0) {
                auto b_inv = b.Inverse();
                std::cout << "Inverse of a transposed is " << b_inv << std::endl;
                std::cout << b_inv << std::endl;
            }
        }
    }
    std::cout << "-------------------------" << std::endl;
}


template <typename T>
void process_matrices(const Vector<std::string>& matrixstringvector) {
    for (const auto& matrixstring : matrixstringvector) {
        auto imported_matrix = Import<T>().ImportMatrixFromString(matrixstring);
        if (imported_matrix.has_value()) {
            std::cout << "Type: " << typeid(T).name() << std::endl;
            execute_matrix_functions(imported_matrix.value());
        } else {
            std::cerr << "Failed to import matrix string: " << matrixstring << std::endl;
        }
    }
}

template <typename... Types>
void process_all_types(const Vector<std::string>& matrixstringvector) {
    (process_matrices<Types>(matrixstringvector), ...);
}


// Helper function to compare floating-point numbers with a tolerance
template<typename T>
bool are_near(T a, T b, T epsilon = 0.3) {
    return std::abs(a - b) < epsilon;
}

// Template function to run the inverse test logic for a specific type T
template <typename T>
int runInverseTestForType() {
    std::cout << "Running InverseRandom test for type: " << typeid(T).name() << std::endl;
    int failure_count = 0;
    const std::size_t inverse_matrix_repetition_count = 50;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(1, 4);     // max matrix size for int, Fraction<int>, and float.
    std::uniform_int_distribution<> long_distrib(1, 10); // max matrix size for long, Fraction<long>, and double.

    for (std::size_t i = 0; i < inverse_matrix_repetition_count; ) {
        std::size_t a;
        if constexpr (std::is_same_v<T, float>) {
            a = distrib(gen);
        } else if constexpr (std::is_same_v<T, double>) {
            a = long_distrib(gen);
        } else if constexpr (std::is_same_v<T, int> || std::is_same_v<T, Fraction<int>>) {
             a = distrib(gen);
        } else if constexpr (std::is_same_v<T, long> || std::is_same_v<T, Fraction<long>>) {
             a = long_distrib(gen);
        } else {
            static_assert(false, "Invalid type");
        }
        Matrix<T> data = Matrix<T>::GetRandomMatrix(a, a, 3);
        Matrix<T> testing;
        T denom;

        try {
            if constexpr (std::is_integral_v<T>) {
                 Pair<T, Matrix<T>> result = data.Inverse();
                 denom = result.first();
                 testing = result.second();
            } else { // Floating point or Fraction<>
                 testing = data.Inverse();
            }

        } catch (const MatrixException::SingularMatrix& ex) {
            continue;
        }
        catch (...) {
             std::cerr << "Error: Caught unknown exception! (size " << a << ")" << std::endl;
             failure_count++;
             break;
        }


        Matrix<T> product = testing * data;
        Matrix<T> identity = Matrix<T>::GetIdentityMatrix(a);

        bool iteration_failed = false;

        if constexpr (std::is_floating_point_v<T>) {
            const T epsilon = 0.3;
            for (std::size_t rowindex = 0; rowindex < product.Height(); ++rowindex) {
                for (std::size_t j = 0; j < product.Width(); ++j) {
                    auto left = product[rowindex, j];
                    auto right = identity[rowindex, j];
                    if (!are_near(left, right, epsilon)) {
                        failure_count++;
                        iteration_failed = true;
                        break;
                    }
                }
                if (iteration_failed) {break;}
            }
        } else if constexpr (std::is_integral_v<T>) {
            bool division_possible = true;
            for (std::size_t rowindex = 0; rowindex < product.Height(); ++rowindex) {
                 // Check divisibility
                 auto matrixelement = product[rowindex, rowindex];
                 if (denom == 0) {
                     std::cerr << "  Error: Integral inverse denominator is zero for size " << a << "!" << std::endl;
                     failure_count++;
                     iteration_failed = true;
                     division_possible = false;
                     break;
                 }
                 if (matrixelement % denom != 0) {
                     std::cerr << "  Error: Integral product diagonal element (" << rowindex << "," << rowindex << ") not divisible by denominator (" << denom << ") for size " << a
                               << ". Element: " << matrixelement << ", Remainder: " << matrixelement % denom << std::endl;
                     failure_count++;
                     iteration_failed = true;
                     division_possible = false;
                     break;
                 }
                 // Perform the division
                 product[rowindex, rowindex] = matrixelement / denom;
            }

             if (division_possible && product != identity) {
                std::cerr << "  Error: Integral product matrix mismatch for size " << a << " after dividing diagonal by denominator " << denom << std::endl;
                std::cerr << "Product:\n" << product << std::endl;
                std::cerr << "Identity:\n" << identity << std::endl;
                failure_count++;
                iteration_failed = true;
             }
        } else if constexpr (IsFraction<T>::value) {
            if (product != identity) {
                std::cerr << "  Error: Fraction product matrix mismatch for size " << a << std::endl;
                std::cerr << "Product:\n" << product << std::endl;
                std::cerr << "Identity:\n" << identity << std::endl;
                failure_count++;
                iteration_failed = true;
            }
        }
        if (!iteration_failed) {
            ++i;
        }

        //Print progress indicator
        if (i > 0 && i % (inverse_matrix_repetition_count / 10) == 0) {
             std::cout << "  Progress for " << typeid(T).name() << ": " << (i * 100 / inverse_matrix_repetition_count) << "%" << std::endl;
        }
    }

    if (failure_count == 0) {
        std::cout << "InverseRandom test for type " << typeid(T).name() << " PASSED." << std::endl;
    } else {
        std::cerr << "InverseRandom test for type " << typeid(T).name() << " FAILED with " << failure_count << " errors." << std::endl;
    }
    return failure_count; // Return non-zero if failures occurred
}

int inverse_test_main() {
    int total_failures = 0;
    total_failures += runInverseTestForType<int>();
    total_failures += runInverseTestForType<double>();
    total_failures += runInverseTestForType<long>();
    total_failures += runInverseTestForType<float>();
    total_failures += runInverseTestForType<Fraction<int>>();
    total_failures += runInverseTestForType<Fraction<long>>();

    if (total_failures == 0) {
        std::cout << "All InverseRandom tests PASSED." << std::endl;
        return 0;
    } else {
        std::cerr << "Total InverseRandom tests FAILED with " << total_failures << " errors across all types." << std::endl;
        return 1;
    }
}



int main() {
    std::cout << "Hello World!" << std::endl;
    const auto start{std::chrono::steady_clock::now()};
    inverse_test_main();
    // auto a = Import<int>().ImportMatrixFromString(ExampleSquareMatrices::b).value();
    if constexpr (false) {
        process_all_types<double, long, Fraction<long>>(ExampleMatrices::examplematrixvector); //will overflow
    }
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(1, 5);

    for (int i = 0; i < 10; ++i) {
        std::size_t height_random = distrib(gen);
        std::size_t width_random = distrib(gen);
        auto t = Matrix<long>::GetRandomMatrix(height_random, width_random, 3);
        execute_matrix_functions(t);
    }
    const auto finish{std::chrono::steady_clock::now()};
    const std::chrono::duration<double> elapsed_seconds{finish - start};
    std::cout << "Elapsed time: ";
    std::cout << elapsed_seconds << '\n';

    return 0;
}
#endif