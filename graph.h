#ifndef GRAPH_H
#define GRAPH_H
#include "Matrix.h"
#include <stdlib.h>
#include "FastList.h"
#include <limits.h>
#include <stdbool.h>
#include <assert.h>


typedef unsigned int vertex;

void dfs_levels_to_console(vertex vertex_first, matrix_t *matrix);

void bfs_levels_to_console(vertex vertex_first, matrix_t *matrix);

void new_vertex(matrix_t * graph, int* weights);

void delete_vertex(matrix_t * graph, vertex remov);

int * dijkstra(matrix_t * graph, vertex start);

bool isconnected(matrix_t * graph);

bool iseuler(matrix_t * graph);

bool issymmetric(matrix_t * graph);

bool isacyclic(matrix_t * graph);

int * topological_sorting(matrix_t * graph);

void changezerostominus1(matrix_t * graph);

void print_order(int * order, int dim);

#endif //GRAPH_H
