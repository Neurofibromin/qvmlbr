/**
 * @file Import.h
 * @brief Defines utility classes for importing data from files.
 *
 * This file provides the `Import` class, which contains template methods
 * for reading matrices, vectors, lines, and vectors of vectors from text files.
 * It uses `std::expected` to handle potential parsing errors such as file
 * not found, type incompatibility, and inconsistent matrix sizes.
 */

#ifndef QVMLBR_IMPORT_H
#define QVMLBR_IMPORT_H

#include <iostream>
#include <fstream>
#include "Matrix.h"
#include "Vector.h"
#include "Exceptions.h"
#include <expected>
#include <sstream>

/**
 * @brief Enumeration defining possible errors during file parsing.
 */
enum parse_error {
    /**< Error code indicating that the specified file was not found. */
    file_not_found = 6,
    /**< Error code indicating that the data type in the file is incompatible
     * with the expected type. */
    type_incompatible = 7,
    /**< Error code indicating that the rows of a matrix in the file have
     * inconsistent sizes. */
    matrix_size_inconsistent = 8,
    empty_matrix = 9
};

/**
 * @brief A template class providing methods for importing data from files.
 *
 * This class offers functionalities to read matrices, vectors, single lines,
 * and vectors of vectors from text files. It uses `std::expected` to return
 * either the successfully parsed data, or an error code of type `parse_error`.
 *
 * @tparam T The default-initializable data type of the elements to be imported.
 */
template <std::default_initializable T> class Import {
public:
    /**
     * @brief Imports one or more matrices from a text file.
     *
     * The file should contain matrix data where each row of a matrix is on a
     * single line, with elements separated by whitespace. Matrices in the file
     * should be separated by one or more empty lines.
     *
     * @param filename The path to the file to import from.
     * @return A `std::expected` containing a vector of `Matrix<T>` objects if
     * the import was successful, or a `parse_error` if an error occurred.
     *
     * @code
     * // Example usage:
     * auto result = Import<int>().ImportMatricesFromFile("input.txt");
     * if (result.has_value()) {
     * auto matrices = result.value();
     * std::cout << "Number of matrices imported: " << matrices.len() << std::endl;
     * for (const auto& matrix : matrices) {
     * std::cout << matrix << std::endl;
     * }
     * } else {
     * std::cerr << "Import error: " << static_cast<int>(result.error()) << std::endl;
     * }
     * @endcode
     *
     * @throws std::bad_alloc If memory allocation fails during matrix creation.
     */
    std::expected<Vector<Matrix<T>>, parse_error> ImportMatricesFromFile(const std::string& filename) {
        /* Example usage:
         *  auto line = Import<int>().ImportMatricesFromFile("input.txt");
         *  if (line.has_value())
         *  {
         *      int abc;
         *      std::cout << (abc = line.value().len());
         *      for (std::size_t i = 0; i < abc; ++i) {
         *          std::cout << line.value()[i] << std::endl;
         *      }
         *  }
         *  else
         *      std::cout << line.error();
         * */
        std::ifstream input_file(filename);
        if (!input_file.is_open()) {
            return std::unexpected(parse_error::file_not_found);
        }

        Vector<Vector<T>> rows;
        Vector<Matrix<T>> res;
        std::string line;
        //TODO: make faster by vector move semantics
        while (std::getline(input_file, line)) {
            std::stringstream ss(line);
            Vector<T> row;
            T element;
            while (ss >> element) {
                //TODO: error handling here
                /*if (ss.fail()) {
                    return std::unexpected(parse_error::type_incompatible);
                }*/
                row.push_back(element);
            }
            /*try {
                ss.exceptions(std::stringstream::failbit);
            }
            catch (const std::ios_base::failure& fail) {
                std::cout << fail.what() << '\n';
                return std::unexpected(parse_error::type_incompatible);
            }*/
            if (!row.empty()) {
                rows.push_back(row);
            }
            else { //one matrix finished
                if (rows.empty()) {
                    continue;
                }
                std::size_t height = rows.len();
                std::size_t width = rows[0].len();
                for (const auto& l_row : rows) {
                    if (l_row.len() != width) {
                        return std::unexpected(parse_error::matrix_size_inconsistent);
                    }
                }
                Vector<T> elements;
                for (const auto& l_row : rows) {
                    for (const auto& l_element : l_row) {
                        elements.push_back(l_element);
                    }
                }
                res.push_back(Matrix<T>(elements, height, width));
                rows.clear(); // Clear the vector, destructing contained vectors.
            }
        }
        // Handle the last matrix if the file doesn't end with an empty line
        if (!rows.empty()) {
            std::size_t height = rows.len();
            std::size_t width = rows[0].len();
            for (const auto& row : rows) {
                if (row.len() != width) {
                    return std::unexpected(parse_error::matrix_size_inconsistent);
                }
            }
            Vector<T> elements;
            for (const auto& row : rows) {
                for (const auto& element : row) {
                    elements.push_back(element);
                }
            }
            res.push_back(Matrix<T>(elements, height, width));
        }

        return res;
    }

    std::expected<Matrix<T>, parse_error> ImportMatrixFromString(const std::string& contentstream) {
        /*
         * usage:

        auto mm = Import<int>().ImportMatrixFromString(ExampleMatrices::b);
        std::cout << mm.value() << std::endl;

        */
        Vector<Vector<T>> rows;
        std::stringstream ss_content(contentstream);
        std::string line;

        while (std::getline(ss_content, line)) {
            if (line.empty()) continue; // skip empty lines (since only one matrix is allowed)

            std::stringstream ss_line(line);
            Vector<T> row;
            T element;

            while (ss_line >> element) {
                row.push_back(element);
                if (ss_line.fail()) {
                    return std::unexpected(parse_error::type_incompatible);
                }
            }

            if (!row.empty()) {
                rows.push_back(std::move(row));
            }
        }

        if (rows.empty()) {
            return std::unexpected(parse_error::empty_matrix);
        }

        const std::size_t height = rows.len();
        const std::size_t width = rows[0].len();

        for (const auto& row : rows) {
            if (row.len() != width) {
                return std::unexpected(parse_error::matrix_size_inconsistent);
            }
        }

        Vector<T> elements;
        for (auto& row : rows) {
            for (auto& element : row) {
                elements.push_back(element);
            }
        }
        return Matrix<T>(std::move(elements), height, width);
    }


    /**
     * @brief Imports a single line of text from a file.
     *
     * Reads the first line from the specified file.
     *
     * @param filename The path to the file to import from.
     * @return A `std::expected` containing the first line of the file as a
     * `std::string` if successful, or a `parse_error` if an error occurred.
     */
    std::expected<std::string,parse_error> ImportLineFromFile(const std::string& filename) {
        std::ifstream input_file(filename);
        if (!input_file.is_open()) {
            return std::unexpected(parse_error::file_not_found);
        }
        std::string line;
        std::getline(input_file, line);
        return line;
    }

    /**
     * @brief Imports a vector of elements from a single line in a file.
     *
     * Reads the first line from the specified file and parses it into a
     * `Vector<T>`, assuming elements are separated by whitespace.
     *
     * @param filename The path to the file to import from.
     * @return A `std::expected` containing the parsed `Vector<T>` if successful,
     * or a `parse_error` if an error occurred.
     */
    std::expected<Vector<T>,parse_error> ImportVectorFromFile(const std::string& filename) {
        std::ifstream input_file(filename);
        if (!input_file.is_open()) {
            return std::unexpected(parse_error::file_not_found);
        }
        std::string line;
        std::getline(input_file, line);
        std::stringstream ss(line);
        Vector<T> row;
        T element;
        while (ss >> element) {
            row.push_back(element);
        }
        return row;
    }

    /**
     * @brief Imports a vector of vectors from a file, where each line represents a vector.
     *
     * Reads the file line by line, parsing each line into a `Vector<T>`, assuming
     * elements are separated by whitespace. Each line in the file becomes an
     * element in the resulting `Vector<Vector<T>>`.
     *
     * @param filename The path to the file to import from.
     * @return A `std::expected` containing the parsed `Vector<Vector<T>>` if
     * successful, or a `parse_error` if an error occurred.
     */
    std::expected<Vector<Vector<T>>,parse_error> ImportVectorOfVectorsFromFile(const std::string& filename) {
        std::ifstream input_file(filename);
        if (!input_file.is_open()) {
            return std::unexpected(parse_error::file_not_found);
        }
        std::string line;
        Vector<Vector<T>> rows;
        while (std::getline(input_file, line)) {
            std::stringstream ss(line);
            Vector<T> row;
            T element;
            while (ss >> element) {
                row.push_back(element);
            }
            rows.push_back(row);
        }
        return rows;
    }
};


#endif //QVMLBR_IMPORT_H