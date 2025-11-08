#ifndef TESTS_H
#define TESTS_H

#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include "Matrix.h"
#include "graph.h"
#include "FastList.h"
#include <time.h>

void invoke_all_test(void);

void testing_row_echelon_bareiss();

void test_determinant();

void testing_all_bareiss();

void testing_write_read();

void testing_bfs_dfs();

void testing_delete_vertex();

void testing_add_vertex();

void testing_dijkstra();

matrix_list_t * get_test_list(void);

void test_issymmetric();

void test_isacyclic();

void test_topological_sorting();

void test_append_to_linked_list(void);

void test_append_to_start(void);

void test_pop_from_list(void);

void test_pow_by2s();

void test_iseuler();

void test_rank();

void test_print_matrix_features(matrix_t * m);

void test_reduced_row_echelon_bareiss();

void test_inverse_bareiss();

void test_bareiss_linear_solver();

#endif //TESTS_H
