#ifndef MATRIX_H
#define MATRIX_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "FastList.h"
#include <assert.h>
#include <time.h>

#define max(a,b)             \
({                           \
    __typeof__ (a) _a = (a); \
    __typeof__ (b) _b = (b); \
    _a > _b ? _a : _b;       \
})

#define min(a,b)             \
({                           \
    __typeof__ (a) _a = (a); \
    __typeof__ (b) _b = (b); \
    _a < _b ? _a : _b;       \
})

class Matrix {
public:
    unsigned int width = 0;
    unsigned int height = 0;
    int* vec = nullptr;

    Matrix() {};
    Matrix(int width, int height);
    Matrix(const Matrix &other);
    int operator[](int i, int j);
    ~Matrix();
    int Rank() const;
    static Matrix linked_list_fill_matrix(FastList list, unsigned int width, unsigned int height);
    int Trace() const;
    determinant();
    transpose();
    IsSquare();
    randomize_matrix(Matrix &m);
    operator*(int a, Matrix b);
    &operator=();
    static Matrix Identity(unsigned int size);
    static Matrix pow_by2s(const Matrix &m, unsigned int exponent);
};

typedef struct matrix_s {
    unsigned int width;
    unsigned int height;
    int* vec;
} matrix_t;

typedef struct matrix_list_node_s {
    matrix_t * element;
    struct matrix_list_node_s * next;
} matrix_list_node_t;

typedef struct matrix_list_s {
    struct matrix_list_node_s * first;
} matrix_list_t;

inline int get_element(const matrix_t * m, unsigned int row, unsigned int coloumn){
    return m->vec[row * m->width + coloumn];
}

inline void set_element(matrix_t * m, unsigned int row, unsigned int coloumn, int value){
    m->vec[row * m->width + coloumn] = value;
}

inline bool is_square_matrix(const matrix_t *m) {
    return (m->height == m->width);
}

matrix_t *summation(const matrix_t * m, const matrix_t * n);

void print_matrix_t_to_console(const matrix_t *m);

void print_matrix_list_t_to_console(const matrix_list_t *list);

matrix_t * constructor_empty(const unsigned int f_width, const unsigned int f_height);

void matrix_free(matrix_t *m);

void matrix_list_free(matrix_list_t *list);

void write_matrix_to_file(const matrix_t *m, FILE *fptr);

void write_matrix_list_to_file(const matrix_list_t * list, FILE * fptr);

int matrix_list_length(const matrix_list_t *list);

void matrix_assignment(const matrix_t *from, matrix_t *to);

void swap_two_rows(matrix_t * m, int a, int b);

void swap_two_coloumns(matrix_t * m, int a, int b);

matrix_t * naive_multiplication(matrix_t *a, matrix_t *b);

void init_matrix_list_from_matrix(matrix_list_t * list, matrix_t *m);

void append_to_matrix_list(matrix_list_t * list, matrix_t * m);

matrix_t * transpose_new(const matrix_t *m);

void transpose_in_place(matrix_t * m);

//matrix_t * constructor_from_matrix(const matrix_t *m);

void add_row_to_row(matrix_t *m, unsigned int source, unsigned int destination, int lambda);

//void linked_list_fill_matrix(matrix_t *m, FastList list);

void multiply_row_by_number(matrix_t *m, unsigned int row, int number);

void multiply_coloumn_by_number(matrix_t *m, unsigned int coloumn, int number);

matrix_list_t * import_from_file(FILE *fptr);

//matrix_t * pow_by2s(matrix_t * m, unsigned int exponent);

int trace(matrix_t * m);

matrix_t * create_random_matrix();

void randomize_matrix(matrix_t * m);

matrix_t * get_identity_matrix(unsigned int size);

matrix_t * generate_random_matrix(unsigned int height, unsigned int width);

matrix_t* augment_with_matrix(const matrix_t * m, const matrix_t *augment);

matrix_t* augment_with_identity(const matrix_t * m);

matrix_list_t * get_random_matrix_list(unsigned int size);

matrix_t * split_augmented_matrix_left(matrix_t *augmented);

matrix_t * split_augmented_matrix_right(matrix_t *augmented);

int determinant(const matrix_t *m);

int row_echelon_bareiss(Matrix * m);

void reduced_row_echelon_bareiss(matrix_t * matr);

int inverse_bareiss(const matrix_t *matr, matrix_t *out);

int bareiss_linear_solver(const matrix_t *matr, matrix_t* b);

#endif //MATRIX_H
