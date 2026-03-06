#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "matrix.h"
#include "logger.h"

Matrix* matrix_create(size_t rows, size_t cols, const AlgebraOperators* algebra) {
    if (!algebra || rows == 0 || cols == 0) {
        LOG_ERROR("Invalid parameters for matrix_create");
        return NULL;
    }
    
    Matrix* m = malloc(sizeof(Matrix));
    if (!m) {
        LOG_ERROR("Failed to allocate matrix structure");
        return NULL;
    }
    
    m->rows = rows;
    m->cols = cols;
    m->algebra = algebra;
    m->data = calloc(rows * cols, algebra->elemSize);
    
    if (!m->data) {
        free(m);
        LOG_ERROR("Failed to allocate matrix data");
        return NULL;
    }
    
    LOG_DEBUG("Matrix created (%zux%zu)", rows, cols);
    return m;
}

void matrix_destroy(Matrix* m) {
    if (!m) return;
    if (m->data) {
        free(m->data);
        m->data = NULL;
    }
    LOG_DEBUG("Matrix destroyed");
    free(m);
}

void* matrix_get(const Matrix* m, size_t row, size_t col) {
    if (!m || row >= m->rows || col >= m->cols)
        return NULL;
    
    return (char*)m->data + (row * m->cols + col) * m->algebra->elemSize;
}

void matrix_set(Matrix* m, size_t row, size_t col, const void* value) {
    void* elem = matrix_get(m, row, col);
    if (elem && value)
        memcpy(elem, value, m->algebra->elemSize);
}

Matrix* matrix_add(const Matrix* a, const Matrix* b) {
    if (a->algebra != b->algebra) {
        LOG_ERROR("Error: incompatible element types\n");
        return NULL;
    }
    
    if (a->rows != b->rows || a->cols != b->cols) {
        LOG_ERROR("Error: incompatible matrix dimensions\n");
        return NULL;
    }
    
    Matrix* result = matrix_create(a->rows, a->cols, a->algebra);
    if (!result) {
        LOG_ERROR("Error: matrix creation failed\n");
        return NULL;
    } 
    
    for (size_t i = 0; i < a->rows; i++) {
        for (size_t j = 0; j < a->cols; j++) {
            void* elemA = matrix_get(a, i, j);
            void* elemB = matrix_get(b, i, j);
            void* elemR = matrix_get(result, i, j);
            a->algebra->addFn(elemA, elemB, elemR);
        }
    }
    
    return result;
}

Matrix* matrix_multiply(const Matrix* a, const Matrix* b) {
    if (!a || !b) {
        LOG_ERROR("NULL matrix");
        return NULL;
    }

    if (a->algebra != b->algebra) {
        LOG_ERROR("Error: incompatible element types\n");
        return NULL;
    }
    
    if (a->cols != b->rows) {
        LOG_ERROR("Error: incompatible matrix dimensions\n");
        return NULL;
    }

    Matrix* result = matrix_create(a->rows, b->cols, a->algebra);

    for(size_t i = 0; i < result->rows; i++){
        for (size_t j = 0; j < result->cols; j++) {
            void* elemR = matrix_get(result, i, j);
            for (size_t k = 0; k < a->cols; k++) {
                void* elemAik = matrix_get(a, i, k);
                void* elemBkj = matrix_get(b, k, j);
                void* mult = malloc(result->algebra->elemSize);
                result->algebra->multiplyFn(elemAik, elemBkj, mult);
                result->algebra->addFn(mult, elemR, elemR);
                free(mult);
            }
        }
    }

    return result;
}

Matrix* matrix_transpose(const Matrix* a){
    Matrix* result = matrix_create(a->cols, a->rows, a->algebra);
    for(size_t i = 0; i < a->rows; i++){
        for (size_t j = 0; j < a->cols; j++) {
            void* elemA = matrix_get(a, i, j);
            matrix_set(result, j, i, elemA);
        }
    }
    return result;
}

void matrix_print(const Matrix* m) {
    if (!m) {
        printf("  (NULL matrix)\n");
        return;
    }
    
    printf(UI_COLOR_BLUE "\n=== МАТРИЦА (%zux%zu) ===\n" UI_COLOR_RESET, 
           m->rows, m->cols);
    
    for (size_t i = 0; i < m->rows; i++) {
        printf("  |");
        for (size_t j = 0; j < m->cols; j++) {
            void* elem = matrix_get(m, i, j);
            if (elem) {
                m->algebra->printFn(elem);
            } else {
                printf("   ???   ");
            }
            if (j < m->cols - 1) printf("  ");
        }
        printf("|\n");
    }
    printf("\n");
}

void matrix_fill_random(Matrix* m, int seed) {
    if (!m) return;
    srand(seed);
    
    for (size_t i = 0; i < m->rows; i++) {
        for (size_t j = 0; j < m->cols; j++) {
            if (m->algebra->elemSize == sizeof(double)) {
                double val = (double)(rand() % 100) / 10.0;
                matrix_set(m, i, j, &val);
            } else {
                struct { double re, im; } c;
                c.re = (double)(rand() % 100) / 10.0;
                c.im = (double)(rand() % 100) / 10.0;
                matrix_set(m, i, j, &c);
            }
        }
    }
    LOG_INFO("Matrix filled with random values (seed=%d)", seed);
}

void matrix_fill_manual(Matrix* m) {
    if (!m) return;
    
    printf(UI_COLOR_CYAN "Введите элементы матрицы (%zux%zu):\n" UI_COLOR_RESET, 
           m->rows, m->cols);
    
    for (size_t i = 0; i < m->rows; i++) {
        for (size_t j = 0; j < m->cols; j++) {
            if (m->algebra->elemSize == sizeof(double)) {
                double val;
                printf("  [%zu][%zu] = ", i, j);
                scanf("%lf", &val);
                matrix_set(m, i, j, &val);
            } else {
                struct { double re, im; } c;
                printf("  [%zu][%zu] (re im) = ", i, j);
                scanf("%lf %lf", &c.re, &c.im);
                matrix_set(m, i, j, &c);
            }
        }
    }
    while (getchar() != '\n');
    LOG_INFO("Matrix filled manually");
}