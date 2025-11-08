# qvlmbr

Basic matrix and graph operations library in C. It is designed to handle matrices of any size.

## Features

### Matrix Library
- **Basic Arithmetic:** Addition, multiplication, and fast exponentiation (power of a matrix).
- **Linear Algebra Operations:**
    - **Transpose:** 
    - **Determinant:**
    - **Rank:** 
    - **Trace:**
    - **Inverse:**
- **Equation Solving:** Solve systems of linear equations of the form `Ax=b` using the Bareiss algorithm.
- **Utilities:**
    - Create empty, identity, or random matrices.
    - Read and write matrices from/to formatted text files.
    - Assign and copy matrix data.

### Graph Library
The graph algorithms are implemented using an adjacency matrix representation, where the matrix elements represent the weights of the edges. A weight of -1 signifies the absence of an edge between two vertices.

- **Traversal Algorithms:**
    - **Depth-First Search (DFS):** 
    - **Breadth-First Search (BFS):**
- **Shortest Path:**
    - **Dijkstra's Algorithm:** 
- **Graph Analysis:**
    - **Connectivity Check:**
    - **Symmetry Check:** 
    - **Euler Circuit:** 
    - **Acyclicity Check:** 
    - **Topological Sort:** 

## Building the Project

### Using CMake (Recommended)
1.  Create a build directory:
    ```bash
    mkdir build && cd build
    ```
2.  Run CMake to configure the project:
    ```bash
    cmake ..
    ```
3.  Compile the project:
    ```bash
    make
    ```
4.  Run the main executable:
    ```bash
    ./qvmlbr
    ```

### Using GCC/G++ Directly
Compile all source files directly from the project root:
```bash
g++ -Wall -Wextra -pedantic *.cpp -o qvmlbr
./qvmlbr
```

## Running Tests
The project includes a comprehensive test suite. To build and run the tests, compile with the `-DRUN_TESTS_ONLY` flag.

```bash
g++ -Wall -Wextra -pedantic *.cpp -o qvmlbr_tests -DRUN_TESTS_ONLY
./qvmlbr_tests
```

## File I/O Format
The library can read and write matrices from/to text files with a specific format:
-   Matrix elements are integers, separated by spaces.
-   Rows are separated by newline characters.
-   Each matrix must be separated from the next by a single empty line.
-   The file must not start with an empty line and must end with a single empty line.

**Example:**
```
1 2 3
4 5 6

7 8
9 10
11 12

```

## Error Handling and Limitations
- **Critical Errors:** Memory allocation failures (`malloc`, `realloc`, `calloc`) are treated as critical and will terminate the program with exit code 3.
- **Operational Errors:** For operations with invalid inputs (e.g., incompatible matrix dimensions for multiplication, non-square matrix for determinant), the function will return without performing the operation. If the function has a return value, it will be a `NULL` pointer or an otherwise invalid value (0 where a sign of ±1 is expected).
- **I/O Errors:** Malformed input files will result in an I/O error, terminating the program with exit code 6.
- **Integer Overflow:** The user is responsible for preventing variable overflow, which can be a non-trivial issue in computations like determinant and rank calculations for matrices with large values.
