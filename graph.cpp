
#include "graph.h"


void dfs_levels_to_console(vertex vertex_first, matrix_t *matrix) {
    //vertex has 0-based indexing always
    int* depth = (int*) calloc(matrix->width, sizeof(int));
    if (depth == NULL) { perror("calloc fault"); exit(3); }
    for (int i = 0; i < matrix->width; ++i) {
        depth[i] = -1;
    }

    int* seen = (int*) calloc(matrix->width, sizeof(int));
    if (seen == NULL) { perror("calloc fault"); exit(3); }
    //calloc initializes each block to 0

    FastList todo;
    todo.append_to_list(vertex_first);
    vertex currently_examined;
    depth[vertex_first] = 0;

    while(todo.head != NULL) {
        currently_examined = todo.pop_from_start();

        printf("Distance of %d from %d: %d\n", currently_examined, vertex_first, depth[currently_examined]);

        for (int i = 0; i<matrix->width; i++) {
            int edge_cost = get_element(matrix, currently_examined, i);
            if (edge_cost != -1 && seen[i] != 1) {
                seen[i] = 1;
                depth[i] = depth[currently_examined] + 1;
                todo.append_to_start_list(i);
            }
        }
    }
    free(seen);
    free(depth);
}

void bfs_levels_to_console(vertex vertex_first, matrix_t *matrix) {
    //vertex has 0-based indexing always

    int* seen = (int*) calloc(matrix->width, sizeof(int));
    if (seen == NULL) { perror("calloc fault"); exit(3); }
    //calloc initializes each block to 0

    FastList current_level;
    FastList next_level;
    current_level.append_to_list(vertex_first);
    vertex currently_examined;
    seen[vertex_first] = 1;
    int distance = 0;
    while(current_level.head != NULL || next_level.head != NULL) {
        if(current_level.head == NULL) {
            distance++;
            current_level.head = next_level.head;
            next_level.head = NULL;
        }
        currently_examined = current_level.pop_from_start();
        printf("Distance of %d from %d: %d\n", currently_examined, vertex_first, distance);

        for (int i = 0; i<matrix->width; i++) {
            int edge_cost = get_element(matrix, currently_examined, i);
            if (edge_cost != -1 && seen[i] != 1) {
                seen[i] = 1;
                next_level.append_to_list(i);
            }
        }
    }
    free(seen);
}

void new_vertex(matrix_t *graph, int *weights) {
    //weights is an int array with lenght: 2*graph->width+1 (the +1 is last),
    //contains v1u, v2u, v3u, .., uv1, uv2, uv3, ..., uu where u is the new vertex
    if(!is_square_matrix(graph)) {
        perror("Not graph");
        exit(7);
    }
    matrix_t * newgraph = (matrix_t *) constructor_empty(graph->width+1, graph->width+1);
    for (int i = 0; i < graph->height; ++i) {
        for (int j = 0; j < graph->width; ++j) {
            set_element(newgraph, i, j, get_element(graph, i, j));
        }
    }
    for (int i = 0; i < graph->width; ++i) {
        set_element(newgraph, graph->height, i, weights[i]);
        set_element(newgraph, i, graph->height, weights[graph->height + i]);
    }
    set_element(newgraph, graph->height, graph->height, weights[2*(graph->height)]);
    matrix_assignment(newgraph, graph);
    matrix_free(newgraph);
}

void delete_vertex(matrix_t *graph, vertex remov) {
    if (!is_square_matrix(graph)) {
        perror("Not graph");
        exit(7);
    }
    if (graph->width == 1) {
        perror("Cannot delete only vertex of graph");
        exit(7);
    }
    matrix_t * newmatrix = constructor_empty(graph->height -1 , graph->height -1 );
    short abovey = 0;
    short abovex = 0;
    for (int i = 0; i < graph->height; ++i) {
        if (i == remov) {
            abovex = 1;
            continue;
        }
        for (int j = 0; j < graph->height; ++j) {
            if (j == remov) {
                abovey = 1;
                continue;
            }
            set_element(newmatrix, i-abovex, j-abovey,
                        get_element(graph, i, j)
            );
        }
        abovey = 0;
    }
    matrix_assignment(newmatrix, graph);
    matrix_free(newmatrix);
}

int * dijkstra(matrix_t *graph, vertex start) {
    //returns array of distances from start, array length is graph->width
    if (!is_square_matrix(graph)) {
        perror("Not graph!");
        exit(7);
    }

    bool * finished = (bool*) malloc(sizeof(bool) * graph->width);
    if(finished == NULL) { perror("Malloc fault"); exit(3); }
    for (int i = 0; i < graph->width; ++i) {
        finished[i] = false;
    }

    int * distance_from_start = (int*) malloc(graph->width * sizeof(int));
    if(distance_from_start == NULL) { perror("Malloc fault"); exit(3); }
    for (int i = 0; i < graph->width; ++i) {
        distance_from_start[i] = INT_MAX;
    }
    distance_from_start[start] = 0;
    vertex current = start;
    for (int i = 0; i < graph->width; ++i) {
        for (int j = 0; j < graph->height; ++j) {
            if ( (!finished[j]) && get_element(graph, current, j) != -1 ) {
                distance_from_start[j] = min(
                    distance_from_start[j],
                    distance_from_start[current] + get_element(graph, current, j)
                );
            }
        }
        finished[current] = true;
        bool is_good_next = false;
        vertex next = 0;
        int tries = 0;
        while(!is_good_next) {
            if(tries == graph->width) {
                free(finished);
                return distance_from_start;
            }
            if(finished[next] == false && distance_from_start[next] != INT_MAX) {
                is_good_next = true;
                break;
            }
            next++;
            tries++;
        }
        current = next;
    }
    free(finished);
    return distance_from_start;
}

bool isconnected(matrix_t * graph) {
    int dim = graph->width;
    int * distances = dijkstra(graph, 0);
    for (int i = 0; i < dim; ++i) {
        if(distances[i] == INT_MAX){
            free(distances);
            return false;
        }
    }
    free(distances);
    return true;
}

bool iseuler(matrix_t *graph) {
    if(!issymmetric(graph)) {
        perror("Euler only for symmetric graphs!");
        exit(7);
    }
    int dim = graph->width;
    //check if connected:
    if(!isconnected(graph)){
        return false;
    }
    //graph is connected, check if each vertex has an even degree
    int isodd = 0;
    for (int i = 0; i < graph->height; ++i) {
        int edgefrom_i = 0;
        for (int j = 0; j < graph->width; ++j) {
            if(get_element(graph, i, j) != -1) {
                edgefrom_i++;
            }
            if(get_element(graph, i, j) != -1 && i == j) {
                edgefrom_i++; //loops should count twice
            }
        }
        isodd += edgefrom_i % 2;
    }
    if(isodd == 0) {
        return true;
    }
    return false;
}

bool issymmetric(matrix_t * graph) {
    if(!is_square_matrix(graph)) {
        return false;
    }
    int dim = graph->height;
    for (int i = 0; i < dim-1; ++i) {
        for (int j = i+1; j < dim; ++j) {
            if(get_element(graph, i, j) != get_element(graph, j, i))
                return false;
        }
    }
    return true;
}

bool isacyclic(matrix_t * graph) {
    int * top = topological_sorting(graph);
    if(top == NULL) {
        free(top);
        return false;
    }
    else {
        free(top);
        return true;
    }
}

int * topological_sorting(matrix_t * graph) {
    if(!is_square_matrix(graph)) {
        perror("Not graph");
        exit(7);
    }
    unsigned int dim  = graph->height;
    bool * sorted = (bool*) calloc(dim, sizeof(bool));
    int * order = (int*) calloc(dim, sizeof(int));
    int i;
    for ( i = 0; i < dim; ++i) {
        //interating over the order
        int goodvertex = dim;
        for (int j = 0; j < dim; ++j) {
            if (sorted[j])
                continue;
            bool isjgood = true;
            //check if jth vertex is okay
            for (int k = 0; k < dim; ++k) {
                //j must have no in-edges
                if( (get_element(graph, k, j) != -1) && sorted[k] != true) {
                    //if there is an edge from k to j - j has an in edge
                    isjgood = false;
                }
            }
            if(isjgood) {
//                printf("found good j: %d\n", j);
                goodvertex = j;
                break;
            }
        }
        if (goodvertex < dim) {
            //j was good
            order[i] = goodvertex;
            //mark j as sorted
            sorted[goodvertex] = true;
        }
        else {
            //there was no j that is good - graph has a cycle
            break;
        }
    }
    if (i < dim) {
        //graph had a cycle
        free(order);
        free(sorted);
        return NULL;
    }
    else {
        //graph did not have a cycle
        free(sorted);
        return order;
    }
}

void changezerostominus1(matrix_t *graph) {
    for (int i = 0; i < graph->height; ++i) {
        for (int j = 0; j < graph->width; ++j) {
            if (0 == get_element(graph, i, j))
                set_element(graph, i, j, -1);
        }
    }
}

void print_order(int *order, int dim) {
    if (order == NULL) {
        printf("NULL\n");
        return;
    }
    for (int i = 0; i < dim-1; i++) {
        printf("%d->", order[i]);
    }
    printf("%d\n", order[dim-1]);
}
