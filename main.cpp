#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include "Matrix.h"
#include "graph.h"
#include "FastList.h"
#include <time.h>
#include "tests.h"

int main(void) {
    printf("Matrix library showcase\n");
    printf("\n");

#ifndef RUN_TESTS_ONLY
    invoke_all_test();
    return 0;

    //create matrix by hand:
    matrix_t * first = (matrix_t *) malloc(sizeof(matrix_t));
    first->height = 2;
    first->width = 2;
    int * firstvec = (int*) calloc(2*2, sizeof(int));
    firstvec[1] = 1;
    firstvec[2] = 10;
    firstvec[3] = 3;
    first->vec = firstvec;
    print_matrix_t_to_console(first);
    matrix_free(first);
    printf("\n");

    //create matrix through functions:
    matrix_t * second = constructor_empty(4,6);
    set_element(second, 2, 3, 10);
    set_element(second, 5, 3, 50);
    set_element(second, 5, 1, 30);
    print_matrix_t_to_console(second);
    matrix_free(second);
    printf("\n");

    //construct matrices from others:
    matrix_t * third = constructor_empty(4,6);
    set_element(third, 2, 3, 10);
    matrix_t * fourth = constructor_from_matrix(third);
    matrix_free(third);
    matrix_free(fourth);

    //assign matrices:
    // only initialized!
    matrix_t * fifth, * sixth;
    fifth = constructor_empty(2,3);
    sixth = (matrix_t *) malloc(sizeof(matrix_t));
    sixth->vec = (int*) malloc(0);
    matrix_assignment(fifth, sixth);
    assert(sixth->width == 2);
    matrix_free(fifth);
    matrix_free(sixth);

    //summation:
    printf("Summation:\n");
    matrix_t * seventh = generate_random_matrix(3, 3);
    matrix_t * eighth = constructor_empty(3, 3);
    randomize_matrix(eighth); //generates larger values
    matrix_t * ninth = summation(seventh, eighth);
    print_matrix_t_to_console(seventh);
    print_matrix_t_to_console(eighth);
    print_matrix_t_to_console(ninth);
    matrix_free(seventh);
    matrix_free(eighth);
    matrix_free(ninth);
    printf("\n");

    //multiplication:
    printf("multiplication:\n");
    matrix_t * tenth = generate_random_matrix(3, 9);
    matrix_t * eleventh = generate_random_matrix(9, 7);
    matrix_t * twelveth = naive_multiplication(tenth, eleventh);
    print_matrix_t_to_console(tenth);
    print_matrix_t_to_console(eleventh);
    print_matrix_t_to_console(twelveth);
    matrix_free(tenth);
    matrix_free(eleventh);
    matrix_free(twelveth);
    printf("\n");

    //topological sorting:
    printf("topological sorting:\n");
    matrix_t *g2 = constructor_empty(4, 4);
    set_element(g2, 0, 1, 1); // 0 → 1
    set_element(g2, 0, 2, 1); // 0 → 2
    set_element(g2, 1, 3, 1); // 1 → 3
    set_element(g2, 2, 3, 1); // 2 → 3
    /// 0 1 1 0
    /// 0 0 0 1
    /// 0 0 0 1
    /// 0 0 0 0
    changezerostominus1(g2);
    int *order2 = topological_sorting(g2);
    print_order(order2, 4); // Expected: 0->1->2->3
    free(order2);
    matrix_free(g2);
    printf("\n");

    //Dijkstra algorithm:
    printf("Dijkstra:\n");
    matrix_t * d2 = constructor_empty(8, 8);
    int d2vec[64] = {
            -1, 1, -1, 1,-1, -1, -1, -1,
            -1, -1, 1, -1, 1, -1, -1, -1,
            -1, -1, -1, -1,-1,  1, -1, -1,
            -1, -1, -1, -1,-1, -1, 1, 1,
            -1, -1, -1, -1,-1, -1, -1, -1,
            -1, -1, -1, -1,-1, -1, -1, -1,
            -1, -1, -1, -1,-1, -1, -1, -1,
            -1, -1, -1, -1,-1, -1, -1, -1,
    };
    memcpy(d2->vec, d2vec, sizeof(d2vec));
    int * dijkstra_vector = dijkstra(d2, 0);
    for (int i = 0; i < 8; ++i) {
        printf("%d: %d\n", i, dijkstra_vector[i]);
    }
    free(dijkstra_vector);
    matrix_free(d2);
    printf("\n");

    //dfs-bfs
    matrix_t * d3 = constructor_empty(8, 8);
    memcpy(d3->vec, d2vec, sizeof(d2vec));
    printf("dfs:\n");
    dfs_levels_to_console(0, d3);
    printf("bfs:\n");
    bfs_levels_to_console(0, d3);
    matrix_free(d3);
    printf("\n");
    return 0;
#endif

#ifdef RUN_TESTS_ONLY
    invoke_all_test();
#endif

}
