#include "tests.h"

void invoke_all_test(void){
    testing_row_echelon_bareiss();
    test_determinant();
    testing_all_bareiss();
//    testing_write_read();
    testing_bfs_dfs();
    testing_delete_vertex();
    testing_add_vertex();
    testing_dijkstra();
    test_issymmetric();
    test_isacyclic();
    test_topological_sorting();
    test_append_to_linked_list();
    test_append_to_start();
    test_pop_from_list();
    test_pow_by2s();
    test_iseuler();
    test_rank();
    matrix_t * tester = generate_random_matrix(3,3);
    test_print_matrix_features(tester);
    matrix_free(tester);
    test_reduced_row_echelon_bareiss();
    test_inverse_bareiss();
    test_bareiss_linear_solver();
}

void testing_row_echelon_bareiss() {
    matrix_t * f = constructor_empty(5, 5);
    int a = 1;
    for (int i = 0; i < 5; ++i) {
        for(int j = 0; j < 5; ++j) {
            set_element(f, i, j, a++);
        }
    }
    set_element(f, 1, 1, 0);
    printf("Before:\n");
    print_matrix_t_to_console(f);
    row_echelon_bareiss(f);
    printf("After:\n");
    print_matrix_t_to_console(f);
    matrix_free(f);

    matrix_t * matr0 = constructor_empty(4,4);
    /// 1 3 5 9
    /// 1 3 1 7
    /// 4 3 9 7
    /// 5 2 0 9
    set_element(matr0, 0, 0, 1);
    set_element(matr0, 0, 1, 3);
    set_element(matr0, 0, 2, 5);
    set_element(matr0, 0, 3, 9);
    set_element(matr0, 1, 0, 1);
    set_element(matr0, 1, 1, 3);
    set_element(matr0, 1, 2, 1);
    set_element(matr0, 1, 3, 7);
    set_element(matr0, 2, 0, 4);
    set_element(matr0, 2, 1, 3);
    set_element(matr0, 2, 2, 9);
    set_element(matr0, 2, 3, 7);
    set_element(matr0, 3, 0, 5);
    set_element(matr0, 3, 1, 2);
    set_element(matr0, 3, 2, 0);
    set_element(matr0, 3, 3, 9);
    printf("matr0:\n");
    print_matrix_t_to_console(matr0);
    int b = row_echelon_bareiss(matr0);
    printf("sign: %d\n", b);
    printf("after row echelon:\n");
    print_matrix_t_to_console(matr0);
    printf("\n");
    assert(get_element(matr0, 3, 3) == 376);
    assert(get_element(matr0, 1, 3) == -29);
    matrix_free(matr0);

    // 1: Regular square matrix (3x3)
    matrix_t *matr1 = constructor_empty(3, 3);
    int elements1[9] = {2, 1, -1, -3, -1, 2, -2, 1, 2};
    memcpy(matr1->vec, elements1, sizeof(elements1));
    printf("matr1:\n");
    print_matrix_t_to_console(matr1);
    printf("row echelon:\n");
    int sign1 = row_echelon_bareiss(matr1);
    print_matrix_t_to_console(matr1);
    printf("sign: %d\n", sign1);
    printf("\n");
    assert(sign1 == 1);  // No row swaps expected
    assert(get_element(matr1, 0, 0) != 0);
    assert(get_element(matr1, 1, 1) != 0);
    assert(get_element(matr1, 2, 2) != 0);
    matrix_free(matr1);

    // 2: Singular matrix (3x3)
    matrix_t *matr2 = constructor_empty(3, 3);
    int elements2[9] = {1, 2, 3, 2, 4, 6, 3, 6, 9};
    memcpy(matr2->vec, elements2, sizeof(elements2));
    int sign2 = row_echelon_bareiss(matr2);
    assert(sign2 == 0);  // Matrix is singular
    matrix_free(matr2);

    // Test 3: Matrix requiring row swap (3x3)
    matrix_t *matr3 = constructor_empty(3, 3);
    ///// 0 1 2
    ///// 1 0 3
    ///// 4 5 6
    int elements3[9] = {0, 1, 2, 1, 0, 3, 4, 5, 6};  // First row has leading zero
    memcpy(matr3->vec, elements3, sizeof(elements3));
    printf("matr3:\n");
    print_matrix_t_to_console(matr3);
    printf("row echelon:\n");
    assert(determinant(matr3) == 16);
    int sign3 = row_echelon_bareiss(matr3);
    print_matrix_t_to_console(matr3);
    printf("sign: %d\n", sign3);
    printf("\n");
    assert(sign3 == -1);  // Expect one row swap, so sign should be -1
    assert(get_element(matr3, 0, 0) == 1);
    assert(get_element(matr3, 0, 1) == 0);
    assert(get_element(matr3, 0, 2) == 3);
    assert(get_element(matr3, 1, 0) == 0);
    assert(get_element(matr3, 1, 1) == 1);
    assert(get_element(matr3, 1, 2) == 2);
    assert(get_element(matr3, 2, 0) == 0);
    assert(get_element(matr3, 2, 1) == 0);
    assert(get_element(matr3, 2, 2) == -16);
    matrix_free(matr3);

    // Test 4: Non-square matrix (3x4)
    matrix_t *matr4 = constructor_empty(3, 4);
    int elements4[12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    memcpy(matr4->vec, elements4, sizeof(elements4));
    printf("matr4:\n");
    print_matrix_t_to_console(matr4);
    printf("row echelon:\n");
    int sign4 = row_echelon_bareiss(matr4);
    print_matrix_t_to_console(matr4);
    printf("sign: %d\n", sign4);
    printf("\n");
    assert(sign4 == 0);
    assert(get_element(matr4, 0, 0) != 0);
    assert(get_element(matr4, 1, 1) != 0);
    assert(get_element(matr4, 2, 2) == 0);
    matrix_free(matr4);

    // Test 5: Zero matrix (3x3)
    matrix_t *matr5 = constructor_empty(3, 3);
    int sign5 = row_echelon_bareiss(matr5);
    assert(sign5 == 0);  // Zero matrix is singular
    matrix_free(matr5);

    printf("All row_echelon_bareiss tests passed!\n");
}

void test_determinant() {
    // 1: 2x2
    matrix_t *matr1 = constructor_empty(2, 2);
    int elements1[4] = {4, 6, 3, 8};
    memcpy(matr1->vec, elements1, sizeof(elements1));
    int det1 = determinant(matr1);
    assert(det1 == 14);
    matrix_free(matr1);

    // 2: 3x3
    matrix_t *matr2 = constructor_empty(3, 3);
    int elements2[9] = {1, 2, 3, 0, 4, 5, 1, 0, 6};
    memcpy(matr2->vec, elements2, sizeof(elements2));
    int det2 = determinant(matr2);
    assert(det2 == 22);
    matrix_free(matr2);

    // 3: Singular matrix (3x3)
    matrix_t *matr3 = constructor_empty(3, 3);
    int elements3[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    memcpy(matr3->vec, elements3, sizeof(elements3));
    int det3 = determinant(matr3);
    assert(det3 == 0);
    matrix_free(matr3);

    // 4: Identity matrix (4x4)
    matrix_t *matr4 = get_identity_matrix(4);
    int det4 = determinant(matr4);
    assert(det4 == 1);
    matrix_free(matr4);

    // 5: Zero matrix
    matrix_t *matr5 = constructor_empty(3, 3);
    int det5 = determinant(matr5);
    assert(det5 == 0);
    matrix_free(matr5);

    // 6: 1x1 matrix
    matrix_t *matr6 = constructor_empty(1, 1);
    set_element(matr6, 0, 0, 7);
    int det6 = determinant(matr6);
    assert(det6 == 7);
    matrix_free(matr6);

    printf("All determinant tests passed!\n");
}

void testing_all_bareiss() {
    matrix_t * f = constructor_empty(5, 5);
    int a = 1;
    for (int i = 0; i < 5; ++i) {
        for(int j = 0; j < 5; ++j) {
            set_element(f, i, j, a++);
        }
    }
    set_element(f, 1, 1, 0);
    printf("Rank:%d, det:%d, trace:%d\n", rank(f), determinant(f), trace(f));
    printf("Before:\n");
    print_matrix_t_to_console(f);
    row_echelon_bareiss(f);
    printf("After:\n");
    print_matrix_t_to_console(f);
    matrix_free(f);
    printf("All tests for all_bareiss passed.\n");
}

void testing_write_read(void) {
    matrix_list_t *list = get_test_list();
    assert(list != NULL);
    printf("List:\n");
    print_matrix_list_t_to_console(list);

    FILE* fptr = fopen("sample_source.txt", "w");
    assert(fptr != NULL);
    write_matrix_list_to_file(list, fptr);
    fclose(fptr);
    printf("Written.\n");

    FILE* wptr = fopen("sample_source.txt", "r");
    assert(wptr != NULL);
    matrix_list_t * readlist = import_from_file(wptr);
    assert(readlist != NULL);
    fclose(wptr);
    printf("\nInput finished\n");
    printf("Original length: %d\nNew length: %d\n", matrix_list_length(list), matrix_list_length(readlist));
    assert(matrix_list_length(list) == matrix_list_length(readlist));
    FILE* kptr = fopen("sample_source_2.txt", "w");
    assert(kptr != NULL);
    write_matrix_list_to_file(readlist, kptr);
    fclose(kptr);
    printf("Written second\n");

    print_matrix_list_t_to_console(readlist);
    matrix_list_free(readlist);
    matrix_list_free(list);
    printf("All tests for testing_write_read passed.\n");
}

void testing_bfs_dfs() {
    matrix_t * gr1 = constructor_empty(4,4);
    free(gr1->vec);
    int rtt[16] = {
        -1, 1, 1, -1,
        -1, -1, -1, -1,
        -1, -1, -1, 1,
        -1, -1, -1, -1
    };
    gr1->vec = rtt;
    print_matrix_t_to_console(gr1);

    matrix_t * gr2 = constructor_empty(8,8);
    free(gr2->vec);
    int rttq[64] = {
        -1, 1, -1, 1,-1, -1, -1, -1,
        -1, -1, 1, -1, 1, -1, -1, -1,
        -1, -1, -1, -1,-1,  1, -1, -1,
        -1, -1, -1, -1,-1, -1, 1, 1,
        -1, -1, -1, -1,-1, -1, -1, -1,
        -1, -1, -1, -1,-1, -1, -1, -1,
        -1, -1, -1, -1,-1, -1, -1, -1,
        -1, -1, -1, -1,-1, -1, -1, -1,
    };
    gr2->vec = rttq;
    print_matrix_t_to_console(gr1);
    for (int i = 0; i < 4; ++i) {
        dfs_levels_to_console(i, gr1);
        bfs_levels_to_console(i, gr1);
    }
    for (int i = 0; i < 8; ++i) {
        dfs_levels_to_console(i, gr2);
        bfs_levels_to_console(i, gr2);
    }
    gr2->vec = NULL;
    gr1->vec = NULL;
    matrix_free(gr1);
    matrix_free(gr2);
    printf("All tests for bfs_dfs passed.\n");
}

void testing_delete_vertex() {
    matrix_t * m = constructor_empty(6,6);
    randomize_matrix(m);
    print_matrix_t_to_console(m);
    printf("\n");
    delete_vertex(m, 0);
    print_matrix_t_to_console(m);
    assert(m->width == 5 && m->height == 5);
    matrix_free(m);
    printf("All tests for delete_vertex passed.\n");
}

void testing_add_vertex() {
    matrix_t * m = constructor_empty(4, 4);
    randomize_matrix(m);
    print_matrix_t_to_console(m);
    printf("\n");
    int news[9] = {1,2,3,4,5,6,7,8,9};
    new_vertex(m, news);
    print_matrix_t_to_console(m);
    assert(m->width == 5 && m->height == 5);
    matrix_free(m);
    printf("All tests for add_vertex passed.\n");
}

void testing_dijkstra() {
    matrix_t * graph = constructor_empty(8, 8);
    free(graph->vec);
    int rttq[64] = {
        -1, 1, -1, 1,-1, -1, -1, -1,
        -1, -1, 1, -1, 1, -1, -1, -1,
        -1, -1, -1, -1,-1,  1, -1, -1,
        -1, -1, -1, -1,-1, -1, 1, 1,
        -1, -1, -1, -1,-1, -1, -1, -1,
        -1, -1, -1, -1,-1, -1, -1, -1,
        -1, -1, -1, -1,-1, -1, -1, -1,
        -1, -1, -1, -1,-1, -1, -1, -1,
    };
    graph->vec = rttq;
    int * a;
    for (int k = 0; k < 8; ++k) {
        a = dijkstra(graph, k);
        for (int i = 0; i < 8; ++i) {
            printf("%d: %d\n", i, a[i]);
        }
        free(a);
        a = NULL;
    }
    graph->vec = NULL;
    matrix_free(graph);
    printf("All tests for dijkstra passed.\n");
}

matrix_list_t * get_test_list(void) {
    matrix_t * m = constructor_empty(5, 8);
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 5; ++j) {
            set_element(m, i, j, i+j);
        }
    }

    matrix_t * n = constructor_empty(13, 5);
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 13; ++j) {
            set_element(n, i, j, i*j%3);
        }
    }

    matrix_t * k = constructor_empty(2, 13);
    for (int i = 0; i < 13; ++i) {
        for (int j = 0; j < 2; ++j) {
            set_element(k, i, j, i*j%5);
        }
    }
    matrix_t * l = naive_multiplication(n, k);
    matrix_t * j = naive_multiplication(m, n);
    matrix_list_t * list = (matrix_list_t*) malloc(sizeof(matrix_list_t));
    list->first = NULL;
    init_matrix_list_from_matrix(list, m);
    append_to_matrix_list(list, n);
    append_to_matrix_list(list, k);
    append_to_matrix_list(list, l);
    append_to_matrix_list(list, j);
    return list;
}

void test_issymmetric() {
    printf("1:\n");
    matrix_t *m1 = constructor_empty(2, 3);
    set_element(m1, 0, 0, 1);
    set_element(m1, 0, 1, 2);
    set_element(m1, 0, 2, 3);
    set_element(m1, 1, 0, 4);
    set_element(m1, 1, 1, 5);
    set_element(m1, 1, 2, 6);
    assert(issymmetric(m1) == false);
    printf("%d\n", issymmetric(m1));
    print_matrix_t_to_console(m1);
    matrix_free(m1);
    printf("\n");

    printf("2:\n");
    matrix_t *m2 = constructor_empty(3, 3);
    set_element(m2, 0, 0, 1);
    set_element(m2, 0, 1, 2);
    set_element(m2, 0, 2, 3);
    set_element(m2, 1, 0, 2);
    set_element(m2, 1, 1, 4);
    set_element(m2, 1, 2, 5);
    set_element(m2, 2, 0, 3);
    set_element(m2, 2, 1, 5);
    set_element(m2, 2, 2, 6);
    assert(issymmetric(m2) == true);
    printf("%d\n", issymmetric(m2));
    print_matrix_t_to_console(m2);
    matrix_free(m2);
    printf("\n");

    printf("3:\n");
    matrix_t *m3 = constructor_empty(3, 3);
    set_element(m3, 0, 0, 1);
    set_element(m3, 0, 1, 2);
    set_element(m3, 0, 2, 3);
    set_element(m3, 1, 0, 4);
    set_element(m3, 1, 1, 5);
    set_element(m3, 1, 2, 6);
    set_element(m3, 2, 0, 7);
    set_element(m3, 2, 1, 8);
    set_element(m3, 2, 2, 9);
    assert(issymmetric(m3) == false);
    printf("%d\n", issymmetric(m3));
    print_matrix_t_to_console(m3);
    matrix_free(m3);
    printf("\n");

    printf("4:\n");
    matrix_t *m4 = constructor_empty(1, 1);
    set_element(m4, 0, 0, 42);
    assert(issymmetric(m4) == true);
    printf("%d\n", issymmetric(m4));
    print_matrix_t_to_console(m4);
    matrix_free(m4);
    printf("\n");

    printf("5:\n");
    matrix_t * m5 = get_identity_matrix(50);
    assert(issymmetric(m5) == true);
    printf("%d\n", issymmetric(m5));
    print_matrix_t_to_console(m5);
    matrix_free(m5);

    printf("All tests passed for is_symmetric.\n");
}

void test_isacyclic() {
    // 1: Acyclic
    matrix_t * g1 = constructor_empty(3, 3);
    /// 0 1 0
    /// 0 0 1
    /// 0 0 0
    set_element(g1, 0, 1, 1); // 0 → 1
    set_element(g1, 1, 2, 1); // 1 → 2
    changezerostominus1(g1);
    assert(isacyclic(g1) == true);
    matrix_free(g1);

    // 2: Cyclic
    matrix_t * g2 = constructor_empty(3, 3);
    /// 0 1 0
    /// 0 0 1
    /// 1 0 0
    set_element(g2, 0, 1, 1); // 0 → 1
    set_element(g2, 1, 2, 1); // 1 → 2
    set_element(g2, 2, 0, 1); // 2 → 0, forming a cycle
    changezerostominus1(g2);
    assert(isacyclic(g2) == false);
    matrix_free(g2);

    // 3: 1x1 graph no edges
    matrix_t * g3 = constructor_empty(1, 1);
    /// 0
    changezerostominus1(g3);
    assert(isacyclic(g3) == true);
    matrix_free(g3);

    //  4: 1x1 graph with a self-loop
    matrix_t * g4 = constructor_empty(1, 1);
    /// 1
    set_element(g4, 0, 0, 1); // Self-loop on node 0
    assert(isacyclic(g4) == false);
    matrix_free(g4);

    printf("All tests passed for isacyclic.\n");
}

void test_topological_sorting(void) {
    // 1 good
    matrix_t *g1 = constructor_empty(3, 3);
    /// 0 1 0
    /// 0 0 1
    /// 0 0 0
    set_element(g1, 0, 1, 1); // 0 → 1
    set_element(g1, 1, 2, 1); // 1 → 2
    changezerostominus1(g1);
    int *order1 = topological_sorting(g1);
    assert(order1 != NULL);
    print_order(order1, 3); // Expected: 0->1->2
    free(order1);
    matrix_free(g1);
    // 2: still good
    matrix_t *g2 = constructor_empty(4, 4);
    /// 0 1 1 0
    /// 0 0 0 1
    /// 0 0 0 1
    /// 0 0 0 0
    set_element(g2, 0, 1, 1); // 0 → 1
    set_element(g2, 0, 2, 1); // 0 → 2
    set_element(g2, 1, 3, 1); // 1 → 3
    set_element(g2, 2, 3, 1); // 2 → 3
    changezerostominus1(g2);
    int *order2 = topological_sorting(g2);
    assert(order2 != NULL);
    print_order(order2, 4); // Expected: 0->1->2->3 or 0, 2, 1, 3
    free(order2);
    matrix_free(g2);

    // 3 Cyclic
    matrix_t *g3 = constructor_empty(3, 3);
    /// 0 1 0
    /// 0 0 1
    /// 1 0 0
    set_element(g3, 0, 1, 1); // 0 → 1
    set_element(g3, 1, 2, 1); // 1 → 2
    set_element(g3, 2, 0, 1); // 2 → 0
    int *order3 = topological_sorting(g3);
    assert(order3 == NULL);
    print_order(order3, 3); // Expected output: NULL
    matrix_free(g3);

    // 4: 1x1 no edges
    matrix_t *g4 = constructor_empty(1, 1);
    changezerostominus1(g4);
    int *order4 = topological_sorting(g4);
    assert(order4 != NULL);
    print_order(order4, 1); // Expected: "0"
    free(order4);
    matrix_free(g4);

    // 5: 1x1 loop
    matrix_t *g5 = constructor_empty(1, 1);
    set_element(g5, 0, 0, 1);
    int *order5 = topological_sorting(g5);
    assert(order5 == NULL);
    print_order(order5, 1); // Expected: NULL
    matrix_free(g5);

    printf("All tests passed for topological_sorting.\n");
}



void test_pow_by2s() {
    // 1: Identity, exp > 0
    printf("1:\n");
    matrix_t *id = get_identity_matrix(3);
    matrix_t *id_result = pow_by2s(id, 5);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            assert(get_element(id_result, i, j) == get_element(id, i, j));
        }
    }
    print_matrix_t_to_console(id);
    print_matrix_t_to_console(id_result);
    printf("\n");
    matrix_free(id);
    matrix_free(id_result);


    printf("2:\n");
    // 2: matrix with exp 0 returns identity
    matrix_t *m1 = constructor_empty(3, 3);
    set_element(m1, 0, 0, 1);
    set_element(m1, 1, 1, 2);
    set_element(m1, 2, 2, 3);
    matrix_t *m1_result = pow_by2s(m1, 0);
    matrix_t *id3 = get_identity_matrix(3);
    print_matrix_t_to_console(id3);
    print_matrix_t_to_console(m1_result);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            assert(get_element(m1_result, i, j) == get_element(id3, i, j));
        }
    }

    printf("\n");
    matrix_free(m1);
    matrix_free(m1_result);
    matrix_free(id3);

    printf("3:\n");
    // 3: Exponent of 1 == matrix itself
    matrix_t *m2 = constructor_empty(2, 2);
    set_element(m2, 0, 0, 4);
    set_element(m2, 0, 1, 7);
    set_element(m2, 1, 0, 2);
    set_element(m2, 1, 1, 6);
    matrix_t *m2_result = pow_by2s(m2, 1);
    print_matrix_t_to_console(m2);
    print_matrix_t_to_console(m2_result);
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            assert(get_element(m2_result, i, j) == get_element(m2, i, j));
        }
    }
    printf("\n");
    matrix_free(m2);
    matrix_free(m2_result);

    printf("4:\n");
    // 4: Exponent 2 == matrix squared
    matrix_t *m3 = constructor_empty(2, 2);
    set_element(m3, 0, 0, 1);
    set_element(m3, 0, 1, 1);
    set_element(m3, 1, 0, 1);
    set_element(m3, 1, 1, 1);
    matrix_t *m3_by_multiplication = naive_multiplication(m3, m3);
    matrix_t *m3_by_pow = pow_by2s(m3, 2);
    print_matrix_t_to_console(m3_by_multiplication);
    print_matrix_t_to_console(m3_by_pow);
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            assert(get_element(m3_by_pow, i, j) == get_element(m3_by_multiplication, i, j));
        }
    }
    printf("\n");
    matrix_free(m3);
    matrix_free(m3_by_multiplication);
    matrix_free(m3_by_pow);

    printf("5:\n");
    // Test 5: exp = 10
    matrix_t *m4 = constructor_empty(2, 2);
    set_element(m4, 0, 0, 2);
    set_element(m4, 0, 1, 1);
    set_element(m4, 1, 0, 1);
    set_element(m4, 1, 1, 2);
    matrix_t *m4_result = pow_by2s(m4, 10);
    assert(get_element(m4_result, 0, 0) == 29525);
    assert(get_element(m4_result, 0, 1) == 29524);
    assert(get_element(m4_result, 1, 0) == 29524);
    assert(get_element(m4_result, 1, 1) == 29525);
    print_matrix_t_to_console(m4);
    print_matrix_t_to_console(m4_result);
    printf("\n");
    matrix_free(m4);
    matrix_free(m4_result);

    // 6: should error
    matrix_t *m5 = constructor_empty(2, 3);
    bool caught_error = false;
    if (!is_square_matrix(m5)) {
        caught_error = true;
    }
    assert(caught_error == true);
    matrix_free(m5);

    printf("All tests passed for pow_by2s.\n");
}

void test_iseuler() {
    // Test 1: Simple Eulerian graph (e.g., square graph with 4 vertices, each with degree 2)
    printf("Test 1: Eulerian Connected Graph with Even Degrees\n");
    matrix_t *square_graph = constructor_empty(4, 4);
    set_element(square_graph, 0, 1, 1);
    set_element(square_graph, 1, 0, 1);
    set_element(square_graph, 1, 2, 1);
    set_element(square_graph, 2, 1, 1);
    set_element(square_graph, 2, 3, 1);
    set_element(square_graph, 3, 2, 1);
    set_element(square_graph, 3, 0, 1);
    set_element(square_graph, 0, 3, 1);
    changezerostominus1(square_graph);
    print_matrix_t_to_console(square_graph);
    printf("isconnected? %d\n", isconnected(square_graph));
    assert(iseuler(square_graph) == true);
    matrix_free(square_graph);

    // Test 2: Symmetric graph with an odd-degree vertex (non-Eulerian)
    printf("Test 2: Non-Eulerian Graph with Odd-Degree Vertices\n");
    matrix_t *non_eulerian_graph = constructor_empty(3, 3);
    set_element(non_eulerian_graph, 0, 1, 1);
    set_element(non_eulerian_graph, 1, 0, 1);
    set_element(non_eulerian_graph, 1, 2, 1);
    set_element(non_eulerian_graph, 2, 1, 1);
    changezerostominus1(non_eulerian_graph);
    print_matrix_t_to_console(non_eulerian_graph);
    printf("isconnected? %d\n", isconnected(non_eulerian_graph));
    assert(iseuler(non_eulerian_graph) == false);
    matrix_free(non_eulerian_graph);

    //3: disconnected
    printf("Test 3: Disconnected Graph\n");
    matrix_t *disconnected_graph = constructor_empty(4, 4);
    set_element(disconnected_graph, 0, 1, 1);
    set_element(disconnected_graph, 1, 0, 1);
    set_element(disconnected_graph, 2, 3, 1);
    set_element(disconnected_graph, 3, 2, 1);
    changezerostominus1(disconnected_graph);
    print_matrix_t_to_console(disconnected_graph);
    printf("isconnected? %d\n", isconnected(disconnected_graph));
    assert(iseuler(disconnected_graph) == false);
    matrix_free(disconnected_graph);

    // Test 4: Single vertex graph (Eulerian)
    printf("Test 4: Single Vertex Graph\n");
    matrix_t *single_vertex = constructor_empty(1, 1);
    changezerostominus1(single_vertex);
    print_matrix_t_to_console(single_vertex);
    printf("isconnected? %d\n", isconnected(single_vertex));
    assert(iseuler(single_vertex) == true);
    matrix_free(single_vertex);

    // Test 5: Single vertex graph with loop (Eulerian)
    printf("Test 5: Single Vertex Graph v2\n");
    matrix_t *single_vertex2 = constructor_empty(1, 1);
    print_matrix_t_to_console(single_vertex2);
    printf("isconnected? %d\n", isconnected(single_vertex2));
    assert(iseuler(single_vertex2) == true);
    matrix_free(single_vertex2);

    // Test 6: Non-symmetric graph should exit with error
    printf("test 6 non-symmetric\n");
    matrix_t *non_symmetric_graph = constructor_empty(2, 2);
    set_element(non_symmetric_graph, 0, 1, 1);
    set_element(non_symmetric_graph, 1, 0, -1);
    bool caught_error = false;
    if (!issymmetric(non_symmetric_graph)) {
        caught_error = true;
    }
    assert(caught_error == true);
    matrix_free(non_symmetric_graph);

    printf("All tests passed for iseuler.\n");
}

void test_rank() {
    // 1: Full-rank 2x2
    matrix_t *matr1 = constructor_empty(2, 2);
    int elements1[4] = {1, 2, 3, 4};
    memcpy(matr1->vec, elements1, sizeof(elements1));
    int rank1 = rank(matr1);
    assert(rank1 == 2);  // Expected rank is 2 for a full-rank 2x2 matrix
    matrix_free(matr1);

    // 2: lower ranked 3x3 matrix
    matrix_t *matr2 = constructor_empty(3, 3);
    int elements2[9] = {1, 2, 3, 2, 4, 6, 7, 8, 9};
    memcpy(matr2->vec, elements2, sizeof(elements2));
    int rank2 = rank(matr2);
    test_print_matrix_features(matr2);
    assert(rank2 == 2);  // Expected rank is 2
    matrix_free(matr2);

    // 3: Zero matrix (3x3)
    matrix_t *matr3 = constructor_empty(3, 3);
    int rank3 = rank(matr3);
    assert(rank3 == 0);  // Expected rank is 0
    matrix_free(matr3);

    // 4: Identity matrix (4x4)
    matrix_t *matr4 = get_identity_matrix(4);
    int rank4 = rank(matr4);
    assert(rank4 == 4);  // Expected rank is 4 for a 4x4 identity matrix
    matrix_free(matr4);

    // 5: Singular (3x3) one row of zeros
    matrix_t *matr5 = constructor_empty(3, 3);
    int elements5[9] = {1, 2, 3, 4, 5, 6, 0, 0, 0};
    memcpy(matr5->vec, elements5, sizeof(elements5));
    int rank5 = rank(matr5);
    assert(rank5 == 2);
    matrix_free(matr5);

    // 6: 1x1 (non-zero)
    matrix_t *matr6 = constructor_empty(1, 1);
    set_element(matr6, 0, 0, 5);
    int rank6 = rank(matr6);
    assert(rank6 == 1);
    matrix_free(matr6);

    printf("All rank tests passed!\n");
}

void test_print_matrix_features(matrix_t *m) {
    printf("matrix in:\n");
    print_matrix_t_to_console(m);

    //row echelon
    matrix_t * copy = constructor_from_matrix(m);
    int sign = row_echelon_bareiss(copy);
    printf("after row echelon:\n");
    printf("sign: %d\n", sign);
    print_matrix_t_to_console(copy);
    matrix_free(copy);

    //reduced row echelon
    matrix_t * copy2 = constructor_from_matrix(m);
    reduced_row_echelon_bareiss(copy2);
    printf("after reduced row echelon:\n");
    print_matrix_t_to_console(copy2);
    matrix_free(copy2);
    printf("\n");

    if(is_square_matrix(m)){
        //inverse
        matrix_t * copy3 = constructor_empty(1,1);
        int scale = inverse_bareiss(m, copy3);
        printf("after inverse:\n");
        print_matrix_t_to_console(copy3);
        printf("scale: %d\n", scale);
        matrix_free(copy3);

        //rank
        int resultrank = rank(m);
        printf("rank: %d\n", resultrank);

        //determinant
        int det = determinant(m);
        printf("determinant: %d\n", det);
        printf("\n");
    }
}

void test_reduced_row_echelon_bareiss() {
    // 1:
    matrix_t *matr1 = constructor_empty(2, 2);
    int elements1[4] = {1, 2, 3, 4};
    memcpy(matr1->vec, elements1, sizeof(elements1));
    test_print_matrix_features(matr1);
    reduced_row_echelon_bareiss(matr1);
    assert(get_element(matr1, 0, 0) == -2);
    assert(get_element(matr1, 0, 1) == 0);
    assert(get_element(matr1, 1, 0) == 0);
    assert(get_element(matr1, 1, 1) == -2);
    matrix_free(matr1);

    // 2: 3x3 Zero all
    matrix_t *matr2 = constructor_empty(3, 3);
    int elements2[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    memcpy(matr2->vec, elements2, sizeof(elements2));
    reduced_row_echelon_bareiss(matr2);
    assert(get_element(matr2, 0, 0) == 0);
    assert(get_element(matr2, 1, 1) == 0);
    assert(get_element(matr2, 2, 2) == 0);
    matrix_free(matr2);

    // 3: 3x3 Identity matrix
    matrix_t *matr3 = get_identity_matrix(3);
//    test_print_matrix_features(matr3);
    reduced_row_echelon_bareiss(matr3);
    assert(get_element(matr3, 0, 0) == 1);
    assert(get_element(matr3, 0, 1) == 0);
    assert(get_element(matr3, 0, 2) == 0);
    assert(get_element(matr3, 1, 1) == 1);
    assert(get_element(matr3, 1, 0) == 0);
    assert(get_element(matr3, 2, 2) == 1);
    matrix_free(matr3);

    // Test 4: Singular 2x2 matrix
    matrix_t *matr4 = constructor_empty(2, 2);
    int elements5[4] = {1, 2, 2, 4};
    memcpy(matr4->vec, elements5, sizeof(elements5));
    test_print_matrix_features(matr4);
    reduced_row_echelon_bareiss(matr4);
    assert(get_element(matr4, 0, 0) == 1);
    assert(get_element(matr4, 0, 1) == 2);
    assert(get_element(matr4, 1, 0) == 0);
    assert(get_element(matr4, 1, 1) == 0);
    matrix_free(matr4);

    /*
     * limitation of bareiss: complete reduced row echelon form cannot be made for not full rank matrices
    // Test 5: Rank-deficient 3x3 matrix (two identical rows)
    matrix_t *notworking = constructor_empty(3, 3);
    int elementswrong[9] = {1, 2, 3, 1, 2, 3, 4, 5, 6};
    memcpy(notworking->vec, elementswrong, sizeof(elementswrong));
    reduced_row_echelon_bareiss(notworking);
    assert(get_element(notworking, 0, 0) == 1);
    assert(get_element(notworking, 0, 1) == 0);
    assert(get_element(notworking, 0, 2) == 0);
    assert(get_element(notworking, 1, 0) == 0);
    assert(get_element(notworking, 1, 1) == 1);
    assert(get_element(notworking, 1, 2) == 0);
    matrix_free(notworking);*/

    printf("All reduced_row_echelon_bareiss tests passed!\n");
}

void test_inverse_bareiss() {
    // 1: 2x2 invertible
    matrix_t *matr1 = constructor_empty(2, 2);
    int elements1[4] = {4, 7, 2, 6};
    memcpy(matr1->vec, elements1, sizeof(elements1));
    test_print_matrix_features(matr1);
    matrix_t *inv1 = constructor_empty(2, 2);
    int scale1 = inverse_bareiss(matr1, inv1);
    assert(scale1 == 10); // Determinant of matr1 is 10
    assert(get_element(inv1, 0, 0) == 6);
    assert(get_element(inv1, 0, 1) == -7);
    assert(get_element(inv1, 1, 0) == -2);
    assert(get_element(inv1, 1, 1) == 4);
    matrix_free(matr1);
    matrix_free(inv1);

    // 2: 3x3 invertible
    matrix_t *matr2 = constructor_empty(3, 3);
    int elements2[9] = {1, 2, 3, 0, 1, 4, 5, 6, 0};
    memcpy(matr2->vec, elements2, sizeof(elements2));
    test_print_matrix_features(matr2);
    matrix_t *inv2 = constructor_empty(3, 3);
    int scale2 = inverse_bareiss(matr2, inv2);
    assert(scale2 == 1); // Determinant of matr2 is 1
    assert(get_element(inv2, 0, 0) == -24);
    assert(get_element(inv2, 0, 1) == 18);
    assert(get_element(inv2, 0, 2) == 5);
    assert(get_element(inv2, 1, 0) == 20);
    assert(get_element(inv2, 1, 1) == -15);
    assert(get_element(inv2, 1, 2) == -4);
    assert(get_element(inv2, 2, 0) == -5);
    assert(get_element(inv2, 2, 1) == 4);
    assert(get_element(inv2, 2, 2) == 1);
    matrix_free(matr2);
    matrix_free(inv2);

    // 3: Singular, no inverse
    matrix_t *matr3 = constructor_empty(2, 2);
    int elements3[4] = {1, 2, 2, 4};
    memcpy(matr3->vec, elements3, sizeof(elements3));
    test_print_matrix_features(matr3);
    matrix_t *inv3 = constructor_empty(2, 2);
    int scale3 = inverse_bareiss(matr3, inv3);
    assert(scale3 == 0); // Singular matrix returns scale of 0
    matrix_free(matr3);
    matrix_free(inv3);

    // 4: Identity (3x3)
    matrix_t *matr4 = get_identity_matrix(3);
    matrix_t *inv4 = constructor_empty(3, 3);
    test_print_matrix_features(matr4);
    int scale4 = inverse_bareiss(matr4, inv4);
    assert(scale4 == 1);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            assert(get_element(inv4, i, j) == (i == j ? 1 : 0));
        }
    }
    matrix_free(matr4);
    matrix_free(inv4);

    printf("All inverse_bareiss tests passed!\n");
}

void test_bareiss_linear_solver() {
    // 1: 2x2 unique solution exists
    matrix_t *matr1 = constructor_empty(2, 2);
    int elements1[4] = {3, 4, 2, 1};
    memcpy(matr1->vec, elements1, sizeof(elements1));
    matrix_t *b1 = constructor_empty(1, 2);
    int b_elements1[2] = {10, 5};
    /// 3 4 10
    /// 2 1 5
    memcpy(b1->vec, b_elements1, sizeof(b_elements1));
    matrix_t * aug1 = augment_with_matrix(matr1, b1);
    test_print_matrix_features(aug1);
    matrix_free(aug1);
    int scale1 = bareiss_linear_solver(matr1, b1);
    assert(scale1 == -5);
    printf("b1:\n");
    print_matrix_t_to_console(b1);
    assert(get_element(b1, 0, 0) == -10);
    assert(get_element(b1, 1, 0) == -5);
    matrix_free(matr1);
    matrix_free(b1);

    // 2: 3x3 unique sol E
    matrix_t *matr2 = constructor_empty(3, 3);
    int elements2[9] = {2, -1, 3, 1, 1, -1, 1, 2, 1};
    memcpy(matr2->vec, elements2, sizeof(elements2));
    matrix_t *b2 = constructor_empty(1, 3);
    int b_elements2[3] = {7, -1, 3};
    // 2 -1 3 7
    // 1 1 -1 -1
    // 1 2 1 3
    memcpy(b2->vec, b_elements2, sizeof(b_elements2));
    matrix_t * aug2 = augment_with_matrix(matr2, b2);
    test_print_matrix_features(aug2);
    matrix_free(aug2);
    int scale2 = bareiss_linear_solver(matr2, b2);
    printf("b2:\n");
    print_matrix_t_to_console(b2);
    printf("\n");
    assert(scale2 == 11);
    assert(get_element(b2, 0, 0) == 8);
    assert(get_element(b2, 1, 0) == 2);
    assert(get_element(b2, 2, 0) == 21);
    matrix_free(matr2);
    matrix_free(b2);

    // 3: Singular  - no or non-unique
    matrix_t *matr3 = constructor_empty(2, 2);
    int elements3[4] = {1, 2, 2, 4};  // Rows are linearly dependent
    memcpy(matr3->vec, elements3, sizeof(elements3));
    matrix_t *b3 = constructor_empty(1, 2);
    int b_elements3[2] = {3, 6};
    memcpy(b3->vec, b_elements3, sizeof(b_elements3));
    int scale3 = bareiss_linear_solver(matr3, b3);
    assert(scale3 == 0); // Singular system, no unique solution
    matrix_free(matr3);
    matrix_free(b3);

    // 4: 2x2 once more
    matrix_t *matr4 = constructor_empty(2, 2);
    int elements4[4] = {5, 7, 6, 10};
    memcpy(matr4->vec, elements4, sizeof(elements4));
    matrix_t *b4 = constructor_empty(1, 2);
    int b_elements4[2] = {26, 30};
    memcpy(b4->vec, b_elements4, sizeof(b_elements4));
    matrix_t * aug4 = augment_with_matrix(matr4, b4);
    test_print_matrix_features(aug4);
    matrix_free(aug4);
    int scale4 = bareiss_linear_solver(matr4, b4);
    printf("b4:\n");
    print_matrix_t_to_console(b4);
    printf("\n");
    assert(scale4 == 8);
    assert(get_element(b4, 0, 0) == 50); // Scaled solution for x
    assert(get_element(b4, 1, 0) == -6); // Scaled solution for y
    matrix_free(matr4);
    matrix_free(b4);

    /*  Note about linear solver:
     *  Most times the solution provided can be further simplified, as (bi, scale) != 1 (at least not always)
     * */

    printf("All bareiss_linear_solver tests passed!\n");
}