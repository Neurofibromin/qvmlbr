#include "Matrix.h"

extern inline int get_element(const matrix_t * m, unsigned int row, unsigned int coloumn);
extern inline void set_element(matrix_t * m, unsigned int row, unsigned int coloumn, int value);
extern inline bool is_square_matrix(const matrix_t *m);

matrix_t *summation(const matrix_t * m, const matrix_t * n) {
    if (m == NULL || n == NULL) {
        perror("Matrix cannot be NULL");
        exit(7);
    }
    if (m->width != n->width || m->height != n->height) {
        perror("Matrix dimensions are not compatible with summation");
        exit(7);
    }
    matrix_t *result = constructor_empty(m->width, n->height);
    for (int i = 0; i < m->height; ++i) {
        for (int j = 0; j < m->width; ++j) {
            set_element(result, i, j, get_element(m, i, j) + get_element(n, i, j));
        }
    }
    return result;
}

void print_matrix_t_to_console(const matrix_t *m) {
    if (m == NULL) {
        perror("Matrix empty, cannot be printed to console");
        return;
    }
    for (int i = 0; i < m->height; ++i) {
        for (int j = 0; j < m->width; ++j) {
            printf("%d ", get_element(m, i, j));
        }
        printf("\n");
    }
}

void print_matrix_list_t_to_console(const matrix_list_t *list) {
    if(list == NULL) {
        perror("Wrong input");
        exit(7);
    }
    matrix_list_node_t * node = list->first;
    if (node != NULL) {
        print_matrix_t_to_console(node->element);
        node = node->next;
    }
    else {
        return;
    }
    while(node != NULL){
        printf("\n");
        print_matrix_t_to_console(node->element);
        node = node->next;
    }
    printf("\n");
}

matrix_t *constructor_empty(const unsigned int f_width, const unsigned int f_height) {
    if(f_height == 0 || f_width == 0) {
        perror("Cannot initialize matrix with dimension 0.");
        return NULL;
    }
    int * f_vec = (int *) calloc(f_height, f_width * sizeof(int));
    if (f_vec == NULL) {
        perror("calloc fault");
        exit(3);
    }
    matrix_t * a = (matrix_t *) malloc(sizeof(matrix_t));
    if (a == NULL) {
        perror("Malloc fault");
        exit(3);
    }
    a->height = f_height;
    a->width = f_width;
    a->vec = f_vec;
    return a;
}

void matrix_free(matrix_t *m) {
    if (m == NULL)
        return;
    free(m->vec);
    free(m);
}

void matrix_list_free(matrix_list_t *list) {
    if(list == NULL) {
        return; //list already freed
    }
    if(list->first == NULL)
        return;
    matrix_list_node_t * current = list->first;
    matrix_list_node_t * following;
    while(current != NULL){
        following = current->next;
        matrix_free(current->element);
        free(current);
        current = following;
    }
    list->first = NULL;
    free(list);
}

void write_matrix_to_file(const matrix_t *m, FILE *fptr) {
    if (fptr == NULL) {
        perror("File pointer NULL");
        exit(6);
    }
    if (m == NULL){
        return;
    }
    for (int i = 0; i < m->height; ++i) {
        for (int j = 0; j < m->width; ++j) {
            fprintf(fptr, "%d ", get_element(m, i, j));
        }
        fprintf(fptr, "\n");
    }
}

void write_matrix_list_to_file(const matrix_list_t *list, FILE *fptr) {
    if (fptr == NULL) {
        perror("File pointer null");
        exit(6);
    }
    if (list == NULL) {
        perror("Empty list");
        exit(7);
    }
    matrix_list_node_t * node = list->first;
    if (node != NULL) {
        write_matrix_to_file(node->element, fptr);
        node = node->next;
    }
    else {
        return;
    }
    while(node != NULL){
        fprintf(fptr, "\n");
        write_matrix_to_file(node->element, fptr);
        node = node->next;
    }
}

int matrix_list_length(const matrix_list_t *list) {
    if(list == NULL)
        return 0;
    int size = 0;
    matrix_list_node_t * node = list->first;
    while(node != NULL) {
        size++;
        node = node->next;
    }
    return size;
}

void matrix_assignment(const matrix_t *from, matrix_t *to) {
    if (from == to)
        return;
    if (from == NULL) {
        perror("matrix empty");
        exit(7);
    }
    to->width = from->width;
    to->height = from->height;
    to->vec = (int*) realloc(to->vec, (from->height)*(from->width)*sizeof(int));
    if (to->vec == NULL) {
        perror("realloc fault");
        exit(3);
    }
    memcpy(to->vec, from->vec, (from->height)*(from->width)*sizeof(int));
}

void swap_two_rows(matrix_t *m, int a, int b) {
    if (a == b)
        return;
    int * temp = (int*) malloc(m->width * sizeof(int));
    if (temp == NULL) { perror("malloc fault"); exit(3); }
    int * row_a = m->vec + a * m->width;
    int * row_b = m->vec + b * m->width;
    memcpy(temp, row_a, m->width * sizeof(int));
    memcpy(row_a, row_b, m->width * sizeof(int));
    memcpy(row_b, temp, m->width * sizeof(int));
    free(temp);
}

void swap_two_coloumns(matrix_t *m, int a, int b) {
    transpose_in_place(m);
    swap_two_rows(m, a, b);
    transpose_in_place(m);
}

matrix_t * naive_multiplication(matrix_t *a, matrix_t *b) {
    if (a == NULL || b == NULL) {
        perror("Empty matrices cannot be multiplied.");
        return NULL;
    }
    if (a->width != b->height){
        if (b->width != a->height) {
            perror("Matrix dimensions are not compatible with multiplication");
            return NULL;
        }
        else{ //swap roles of a and b
            matrix_t * c = a;
            a = b;
            b = c;
        }
    } //now a width and b height are equal

    unsigned int prodlength = a->width;
    int current = 0;
    matrix_t * result = constructor_empty(b->width, a->height);
    for (int i = 0; i < result->height; ++i) {
        for (int j = 0; j < result->width; ++j) {
            //calculating [i, j] of result
            for (int internal = 0; internal < prodlength; ++internal) {
                current += get_element(a, i, internal) * get_element(b, internal, j);
            }
            set_element(result, i, j, current);
            current = 0;
        }
    }
    return result;
}

void init_matrix_list_from_matrix(matrix_list_t * list, matrix_t *m) {
    if (m == NULL) {
        perror("matrix cannot be NULL");
        return;
    }
    if(list->first == NULL) {
        list->first = (matrix_list_node_t*) malloc(sizeof(matrix_list_node_t));
        if (list->first == NULL) {
            perror("malloc fault");
            exit(3);
        }
        list->first->element = m;
        list->first->next = NULL;
    }
    else {
        perror("list already initialized");
        return;
    }
}

void append_to_matrix_list(matrix_list_t * list, matrix_t * m) {
    if(list->first == NULL) {
        init_matrix_list_from_matrix(list, m);
        return;
    }
    if (m == NULL) {
        perror("matrix cannot be NULL");
        return;
    }
    matrix_list_node_t * node = list->first;
    while(node->next != NULL) {
        node = node->next;
    }
    matrix_list_node_t * newnode = (matrix_list_node_t*) malloc(sizeof(matrix_list_node_t));
    if (newnode == NULL) {
        perror("malloc fault");
        exit(3);
    }
    node->next = newnode;
    newnode->element = m;
    newnode->next = NULL;
}

matrix_t * transpose_new(const matrix_t *m) {
    matrix_t * newmatrix = constructor_empty(m->height, m->width); //width and height switched for transposition
    for (int i = 0; i < m->height; ++i) {
        for (int j = 0; j < m->width; ++j) {
            set_element(newmatrix, j, i, get_element(m, i, j));
        }
    }
    return newmatrix;
}

void Transpose_in_place() {
    matrix_t * newmatrix = transpose_new(m);
    matrix_assignment(newmatrix, m);
    matrix_free(newmatrix);
}

Matrix::Matrix(const Matrix &other) {
    width = other.width;
    height = other.height;
    vec = new int[other.width*other.height];
    memcpy(vec, other.vec, (other.height)*(other.width)*sizeof(int));
}

void add_row_to_row(matrix_t *m, unsigned int source, unsigned int destination, int lambda) {
    if (source > m->height || destination > m-> height) {
        perror("Out of bounds exception");
        return;
    }
    for (int i = 0; i < m->width; ++i) {
        set_element(m, destination, i, get_element(m, destination, i) + get_element(m, source, i) * lambda);
    }
}

Matrix Matrix::linked_list_fill_matrix(FastList list, unsigned int width, unsigned int height) {
    Matrix m = Matrix(width, height);
    FastList::list_node * node = list.head;
    for (int i = 0; i < m.height; ++i) {
        for (int j = 0; j < m.width; ++j) {
            m[i, j] = node->value;
            node = node->next;
        }
    }
}

void multiply_row_by_number(matrix_t *m, unsigned int row, int number) {
    //row 0 based index
    if (row >= m->height) {
        perror("Out of bounds exception");
        exit(7);
    }
    for (int i = 0; i < m->width; ++i) {
        m->vec[row * m->width + i] *= number;
    }
}

void multiply_coloumn_by_number(matrix_t *m, unsigned int coloumn, int number) {
    transpose_in_place(m);
    multiply_row_by_number(m, coloumn, number);
    transpose_in_place(m);
}

matrix_list_t * import_from_file(FILE *fptr) {
    if (fptr == NULL) {
        perror("File pointer null");
        exit(6);
    }
    matrix_list_t * list = (matrix_list_t *) malloc(sizeof(matrix_list_t));
    if (list == NULL) {
        perror("Malloc fault");
        exit(3);
    }
    list->first = (matrix_list_node_t*) malloc(sizeof(matrix_list_node_t));
    int number_of_matrices = 0;
    matrix_t * current_matrix;
    matrix_list_node_t * node = list->first;
    node->next = NULL;
    int read_char_number;
    char c;
    do { //while (read_char_number > 0);
        // start reading new matrix here
        int current_width = 0;
        int width = 0;
        int current_height = 0;
        int height = 0;
        int chars_since_last_line = 1; //problem here
        int chars_since_last_whitespace = 1; //or here, last empty line creates matrix of {0}
        int number_as_number;
        int digits_max = 7;
        int digits_current = 0;
        bool input_ok = true;
        bool endofmatrix = false;

        if(number_of_matrices>0) {
            node->next = (matrix_list_node_t*) malloc(sizeof(matrix_list_node_t));
            if (node->next == NULL) { perror("Malloc fault"); exit(3); }
            node = node->next;
        }

        char * number_as_char = (char*) malloc(sizeof(char)*8);
        if (number_as_char == NULL) { perror("Malloc fault"); exit(3); }

        FastList matrix_elements_list;

        while(!endofmatrix && input_ok) {
            if(digits_current == digits_max) {
                number_as_char = (char*) realloc(number_as_char, sizeof(char)*(digits_max+1 + 8));
                if (number_as_char == NULL) { perror("realloc fault"); exit(3); }
                digits_max += 8;
            }
            read_char_number = fscanf(fptr, "%c", &c);
            // printf("Read char: %c\n", c);
            if(chars_since_last_line == 0 && c == '\n') {
                endofmatrix = true;
                chars_since_last_line = 0;
                chars_since_last_whitespace = 0;
            }
            if((c == ' ' || c == '\n') && chars_since_last_whitespace != 0) { //if line ends in ' \n' (with space before newline) it will be treated as end of matrix.
                number_as_char[digits_current] = '\0';
                number_as_number = atoi(number_as_char);
                matrix_elements_list.append_to_list(number_as_number);
                digits_current = 0;
                current_width++;
                chars_since_last_whitespace = 0;
            }
            if((chars_since_last_line != 0 || chars_since_last_whitespace != 0) && c == '\n') {
                chars_since_last_line = 0;
                chars_since_last_whitespace = 0;
                if(current_height != 0) {
                    if (current_width != width) {
                        perror("Matrix width inconsistent");
                        input_ok = false;
                    }
                }
                if(current_height == 0) {
                    width = current_width;
                }
                current_height++;
                current_width = 0;
            }
            if (isdigit(c)) {
                number_as_char[digits_current] = c;
                digits_current++;
                chars_since_last_line++;
                chars_since_last_whitespace++;
            }
            if(!(isdigit(c)||c=='\n'||c==' '))
                input_ok = false;

        }
        height = current_height;

        if(!input_ok) {
            perror("Wrong input in input file");
            current_matrix = constructor_empty(1,1);
            node->element = current_matrix;
            node->next = NULL;
            matrix_list_free(list);
            free(number_as_char);
            return NULL;
        }
        else {
            current_matrix = constructor_empty(width, height);
            assert(width*height == matrix_elements_list.list_length());
            linked_list_fill_matrix(current_matrix, matrix_elements_list);
            free(number_as_char);
        }
        node->element = current_matrix;
        node->next = NULL;
        number_of_matrices++;
    } while (read_char_number > 0);

    if (number_of_matrices == 0) {
        matrix_list_free(list);
        return NULL;
    }
    return list;
}

Matrix pow_by2s(const Matrix &m, unsigned int exponent){
    if (!m.IsSquare()){
        perror("Only sqr!");
        exit(7);
    }
    Matrix result = Matrix::Identity(m.width);
    Matrix helper = Matrix::Identity(m.width);
    if(exponent > 0)
        result = m;
    while(exponent > 1){
        if (exponent % 2 == 1){
            matrix_t * newmatrix = naive_multiplication(result, helper);
            matrix_assignment(newmatrix, helper);
            matrix_free(newmatrix);
            exponent--;
        }
        matrix_t * newmatrix = naive_multiplication(result, result);
        matrix_assignment(newmatrix, result);
        matrix_free(newmatrix);
        exponent /= 2;
    }
    Matrix newmatrix = naive_multiplication(result, helper);
    result = newmatrix;
    return result;
}

int Matrix::Trace() const {
    if(!IsSquare()){
        perror("Not square matrix!");
        exit(7);
    }
    int dim = height;
    int trace = 0;
    for (int i = 0; i < dim; i++)
    {
        trace += this[i,i]; //todo: does not work
    }    
    return trace;
}

matrix_t * create_random_matrix() {
    srand(time(NULL));
    int dimx = rand() % 10 + 1;
    int dimy = rand() % 10 + 1;
    matrix_t * m = constructor_empty(dimx, dimy);
    for (int i = 0; i < dimy; ++i) {
        for (int j = 0; j < dimx; ++j) {
            set_element(m, i, j, rand());
        }
    }
    return m;
}

void Matrix::randomize_matrix(Matrix &m) {
    srand(time(NULL));
    for (int i = 0; i < m.height; ++i) {
        for (int j = 0; j < m.width; ++j) {
            m[i, j] = rand();
        }
    }
}

Matrix Matrix::Identity(unsigned int size) {
    Matrix m = Matrix(size, size);
    for (int i = 0; i < size; ++i) {
        m[i,i] = 1;
    }
    return &m; //todo: ensure pointer is not invalidated
}

matrix_t * generate_random_matrix(unsigned int height, unsigned int width) {
    srand(time(NULL));
    matrix_t * m = constructor_empty(width,height);
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            set_element(m, i, j, rand() % 10 +1 );
        }
    }
    return m;
}

matrix_t* augment_with_matrix(const matrix_t * m, const matrix_t *augment) {
    if (m == NULL || augment == NULL) {
        perror("Augmenting with or to null!");
        return NULL;
    }
    if (m->height != augment->height) {
        perror("Augmentation failed, matrices have different heights\n");
        exit(3);
    }
    int rows = m->height;
    int cols_matr = m->width;
    int cols_augment = augment->width;
    matrix_t *augmented = constructor_empty(cols_matr + cols_augment, rows);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols_matr; ++j) {
            set_element(augmented, i, j, get_element(m, i, j));
        }
    }
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols_augment; ++j) {
            set_element(augmented, i, cols_matr + j, get_element(augment, i, j));
        }
    }
    return augmented;
}

matrix_t* augment_with_identity(const matrix_t * m) {
    if (m == NULL) {
        return NULL;
    }
    int size = m->height;
    matrix_t * identity_matrix = get_identity_matrix(size);
    matrix_t * augmented = augment_with_matrix(m, identity_matrix);
    matrix_free(identity_matrix);
    return augmented;
}

matrix_list_t * get_random_matrix_list(unsigned int size) {
    matrix_list_t * list = (matrix_list_t*) malloc(sizeof(matrix_list_t));
    list->first = NULL;
    for(int i = 0 ; i < size ; ++i) {
        append_to_matrix_list(list, create_random_matrix());
    }
    return list;
}

matrix_t * split_augmented_matrix_left(matrix_t *augmented) {
    int size = augmented->height;
    int augmented_cols = augmented->width;

    if (augmented_cols != size * 2) {
        perror("Augmented matrix does not have the expected dimensions\n");
        exit(7);
    }
    matrix_t *left = constructor_empty(size, size);
    // Split the augmented matrix
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            set_element(left, i, j, get_element(augmented, i, j));
        }
    }
    return left;
}

matrix_t * split_augmented_matrix_right(matrix_t *augmented) {
    int size = augmented->height;
    int augmented_cols = augmented->width;

    if (augmented_cols != size * 2) {
        perror("Augmented matrix does not have the expected dimensions\n");
        exit(7);
    }
    matrix_t *right = constructor_empty(size, size);
    // Split the augmented matrix
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            set_element(right, i, j, get_element(augmented, i, j + size));
        }
    }
    return right;
}

int determinant(const matrix_t *m) {
    if(!is_square_matrix(m)) {
        perror("not square!");
        exit(3);
    }
    matrix_t * copy = constructor_empty(1,1);
    matrix_assignment(m, copy);
    int sign = row_echelon_bareiss(copy);
    if (sign == 0){
        matrix_free(copy);
        return 0;
    }
    int dim = m->height;
    int res = sign * get_element(copy, dim-1, dim-1);
    matrix_free(copy);
    return res;
}

int Matrix::rank() {
    // for not square matrix returns -1
    if (!IsSquare()) {
        perror("Matrix is not square!");
        return -1;
    }
    Matrix other = Matrix(this);
    row_echelon_bareiss(&other);
    int dim = other.width;
    int f;
    for (f = 0; f < dim; ++f) {
        if (other[f,f] == 0) //todo: why does this not work?
            break;
    }
    return f;
}

int row_echelon_bareiss(Matrix * matr) {
    // returns the sign (parity of number of inversions in row permutation)
    // returns 0 if matrix is singular
    // the determinant will be in the lower right corner of the in-place modified matrix (is square)
    // also works on non-square matrices
    if (matr == NULL){
        perror("matrix cannot be NULL");
        exit(7);
    }
    int h = matr->height;
    int w = matr->width;
    if (h == 0 || w==0) {
        perror("wrong dimension");
        exit(7);
    }
    int sign = 1;
    int old_pivot = 1;
    for(int k = 0; k < h -1; k++){
        if (get_element(matr, k, k) == 0) {
            int swap_row = -1;
            for (int i = k + 1; i < h; i++) {
                if (get_element(matr, i, k) != 0) {
                    swap_row = i;
                    break;
                }
            }
            if (swap_row == -1) {
                // perror("Matrix is singular");
                // exit(7);
                return 0;
            }
            swap_two_rows(matr, swap_row, k);
            sign = -sign;
        }
        int pivot = get_element(matr, k, k);
        for (int i = k + 1; i < h; i++) {
            int factor = get_element(matr, i, k);

            for (int j = k; j < w; j++) {
                int temp = pivot * get_element(matr, i, j) - factor * get_element(matr, k, j);
                if (k != 0) {
                    temp /= old_pivot;
                }
                set_element(matr, i, j, temp);
            }
        }
        old_pivot = pivot;
    }
    return sign;
}

void reduced_row_echelon_bareiss(matrix_t *matr) {
    if (matr == NULL) {
        perror("matrix cannot be NULL");
        exit(7);
    }
    int h = matr->height;
    int w = matr->width;
    int sign = row_echelon_bareiss(matr);
    if (sign == 0) {
        perror("No reduced form, matrix is singular!");
        return;
    }
    int old_pivot = 1;
    // Backward substitution to zero out elements above the diagonal
    for (int k = h - 1; k > 0; k--) {
        if (get_element(matr, k, k) == 0) {
            int swap_row = -1;
            for (int i = k + 1; i < h; i++) {
                if (get_element(matr, i, k) != 0) {
                    swap_row = i;
                    break;
                }
            }
            if (swap_row == -1) {
                perror("Matrix is singular");
                //exit(7);
                return;
            }
            swap_two_rows(matr, swap_row, k);
            sign = -sign;
        }
        int pivot = get_element(matr, k, k);
        for (int i = k - 1; i >= 0; i--) {
            int factor = get_element(matr, i, k);
            for (int j = 0; j < w; j++) {
                int temp = pivot * get_element(matr, i, j) - factor * get_element(matr, k, j);
                temp /= old_pivot;
                set_element(matr, i, j, temp);
            }
        }
        old_pivot = pivot;
    }
}

int inverse_bareiss(const matrix_t *matr, matrix_t *out) {
    // out will be modified to contain inverse matrix,
    // but a scaling factor (denominator) is returned as the elements of the true inverse are not integers
    // returns 0 if no inverse can be found, this is okay, because scaling factor (denominator) could never be 0
    if (matr == NULL) {
        perror("matrix cannot be NULL");
        exit(7);
    }
    int matrix_height = matr->height;
    int w = matr->width;
    //    printf("matrix input:\n");
//    print_matrix_t_to_console(matr);
//    printf("\n");
    if (!is_square_matrix(matr)){
//        perror("not square matrix has no inverse");
        return 0;
    }
    int det = determinant(matr);
    if (det == 0) {
//        perror("Matrix is singular, can't invert");
        return 0;
    }
    matrix_t * newmatr = augment_with_identity(matr);
//    printf("matrix after augment:\n");
//    print_matrix_t_to_console(newmatr);
//    printf("\n");
    reduced_row_echelon_bareiss(newmatr);
//    printf("augmented matrix after red_row_ech:\n");
//    print_matrix_t_to_console(newmatr);
//    printf("\n");
    int scale = get_element(newmatr, matrix_height - 1, matrix_height - 1);
//    printf("scale: %d\n", scale);
    for (int i = 0; i < matrix_height; i++) {
        int row_scale = get_element(newmatr,i,i) / scale;
//        printf("row scale  %d\n",row_scale);
        for (int j = 0; j < matrix_height; j++) {
            int temp = get_element(newmatr, i, j + matrix_height) / row_scale;
            set_element(newmatr, i, j + matrix_height, temp);
        }
    }
    matrix_t *right = split_augmented_matrix_right(newmatr);
//    printf("right:\n");
//    print_matrix_t_to_console(right);
//    printf("\n");
    matrix_assignment(right, out);
    matrix_free(right);
    matrix_free(newmatr);
    return scale;
}

int bareiss_linear_solver(const matrix_t *matr, matrix_t *b) {
    // b in place modified, scale is returned
    if (matr == NULL || b == NULL){
        perror("matrix and solution cannot be NULL");
        exit(7);
    }
    int matrix_height = matr->height;
    int matrix_width = matr->width;
    int solution_height = b->height;
    if (matrix_height == 0 || matrix_width == 0) {
        perror("wrong dimension");
        exit(7);
    }
    if (solution_height != matrix_height) {
        perror("wrong dimension");
        exit(7);
    }
    if (!is_square_matrix(matr)) {
        perror("Not square!");
        exit(7);
    }
    matrix_t * augmented = augment_with_matrix(matr, b);
    reduced_row_echelon_bareiss(augmented);
    int scale = get_element(augmented, matrix_width-1, matrix_width-1);
    if (scale == 0) {
        //solution not unique or no solution
        matrix_free(augmented);
        return 0;
    }
    matrix_t * solution = b;
//    printf("after solving:\n");
//    print_matrix_t_to_console(augmented);
//    printf("\n");
    for (int i = 0; i < solution_height; ++i) {
        int t = get_element(augmented, i, matrix_width);
        int diag = get_element(augmented, i, i);
        if (diag != 0)
            set_element(solution, i, 0, t*scale/diag);
        else
            set_element(solution, i, 0, t);
    }
    matrix_free(augmented);
    return scale;
}