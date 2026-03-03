#ifndef __MATRIX_H_
#define __MATRIX_H_

#include <stddef.h>
#include "algebra.h"

typedef struct Matrix {
    size_t rows;
    size_t cols;
    void* data;
    AlgebraOperators* algebra;
} Matrix;

Matrix* matrix_create(size_t rows, size_t cols, AlgebraOperators* ops);
void matrix_destroy(Matrix* m);
void* matrix_get(Matrix* m, size_t row, size_t col);
void matrix_set(Matrix* m, size_t row, size_t col, void* value);
Matrix* matrix_add(Matrix* a, Matrix* b);
Matrix* matrix_multiply(Matrix* a, Matrix* b);
Matrix* matrix_transpose(Matrix* m);
void matrix_print(Matrix* m);
void matrix_fill_random(Matrix* m, int seed);
void matrix_fill_manual(Matrix* m);

#endif                                       