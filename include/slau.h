#ifndef __SLAU_H_
#define __SLAU_H_

#include <stddef.h>
#include <stdbool.h>
#include "matrix.h"

typedef enum {
    SLAU_OK = 0,
    SLAU_ERR_INVALID = 1,
    SLAU_ERR_SINGULAR = 2,
    SLAU_ERR_ALLOC = 3,
    SLAU_ERR_TYPE = 4
} SlauStatus;

#define SLAU_EPS 1e-12

SlauStatus slau_gauss(const Matrix* A, const double* b, double* x, bool pivot);
SlauStatus slau_lu_decompose(const Matrix* A, Matrix* LU);
SlauStatus slau_lu_solve(const Matrix* LU, const double* b, double* x);

SlauStatus slau_fill_random_matrix(Matrix* A, int* seed, double min, double max);
SlauStatus slau_fill_random_vector(double* v, size_t n, int* seed, double min, double max);
SlauStatus slau_fill_hilbert(Matrix* A);

SlauStatus slau_matvec(const Matrix* A, const double* x, double* y);
double slau_norm2(const double* v, size_t n);
double slau_residual_norm(const Matrix* A, const double* x, const double* b);
double slau_relative_error(const double* x, const double* x_ref, size_t n);

const char* slau_status_str(SlauStatus status);

#endif
