#include "slau.h"
#include "logger.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

static SlauStatus slau_check_square_double(const Matrix* A) {
    if (!A || !A->algebra || !A->data) return SLAU_ERR_INVALID;
    if (A->rows != A->cols) return SLAU_ERR_INVALID;
    if (A->algebra->elemSize != sizeof(double)) return SLAU_ERR_TYPE;
    return SLAU_OK;
}

static double slau_rand_uniform(int* seed, double min, double max) {
    unsigned int x = (unsigned int)(*seed);
    x = x * 1103515245u + 12345u;
    *seed = (int)x;
    double r = (double)(x & 0x00ffffff) / (double)0x01000000;
    return min + (max - min) * r;
}

const char* slau_status_str(SlauStatus status) {
    switch (status) {
        case SLAU_OK: return "OK";
        case SLAU_ERR_INVALID: return "Invalid input";
        case SLAU_ERR_SINGULAR: return "Singular matrix";
        case SLAU_ERR_ALLOC: return "Allocation failed";
        case SLAU_ERR_TYPE: return "Unsupported matrix type";
        default: return "Unknown error";
    }
}

SlauStatus slau_gauss(const Matrix* A, const double* b, double* x, bool pivot) {
    if (!b || !x) return SLAU_ERR_INVALID;
    SlauStatus st = slau_check_square_double(A);
    if (st != SLAU_OK) return st;

    size_t n = A->rows;
    double* a = (double*)malloc(n * n * sizeof(double));
    double* rhs = (double*)malloc(n * sizeof(double));
    if (!a || !rhs) {
        free(a);
        free(rhs);
        return SLAU_ERR_ALLOC;
    }

    memcpy(a, A->data, n * n * sizeof(double));
    memcpy(rhs, b, n * sizeof(double));

    for (size_t k = 0; k < n; k++) {
        size_t pivot_row = k;
        if (pivot) {
            double max_val = fabs(a[k * n + k]);
            for (size_t i = k + 1; i < n; i++) {
                double v = fabs(a[i * n + k]);
                if (v > max_val) {
                    max_val = v;
                    pivot_row = i;
                }
            }
            if (max_val < SLAU_EPS) {
                free(a);
                free(rhs);
                return SLAU_ERR_SINGULAR;
            }
            if (pivot_row != k) {
                for (size_t j = 0; j < n; j++) {
                    double tmp = a[k * n + j];
                    a[k * n + j] = a[pivot_row * n + j];
                    a[pivot_row * n + j] = tmp;
                }
                double tmpb = rhs[k];
                rhs[k] = rhs[pivot_row];
                rhs[pivot_row] = tmpb;
            }
        } else {
            if (fabs(a[k * n + k]) < SLAU_EPS) {
                free(a);
                free(rhs);
                return SLAU_ERR_SINGULAR;
            }
        }

        for (size_t i = k + 1; i < n; i++) {
            double factor = a[i * n + k] / a[k * n + k];
            a[i * n + k] = 0.0;
            for (size_t j = k + 1; j < n; j++) {
                a[i * n + j] -= factor * a[k * n + j];
            }
            rhs[i] -= factor * rhs[k];
        }
    }

    for (size_t i = n; i-- > 0; ) {
        double sum = rhs[i];
        for (size_t j = i + 1; j < n; j++) {
            sum -= a[i * n + j] * x[j];
        }
        if (fabs(a[i * n + i]) < SLAU_EPS) {
            free(a);
            free(rhs);
            return SLAU_ERR_SINGULAR;
        }
        x[i] = sum / a[i * n + i];
    }

    free(a);
    free(rhs);
    return SLAU_OK;
}

SlauStatus slau_lu_decompose(const Matrix* A, Matrix* LU) {
    SlauStatus st = slau_check_square_double(A);
    if (st != SLAU_OK) return st;
    if (!LU || !LU->algebra || !LU->data) return SLAU_ERR_INVALID;
    if (LU->rows != A->rows || LU->cols != A->cols) return SLAU_ERR_INVALID;
    if (LU->algebra->elemSize != sizeof(double)) return SLAU_ERR_TYPE;

    size_t n = A->rows;
    memcpy(LU->data, A->data, n * n * sizeof(double));

    double* lu = (double*)LU->data;
    for (size_t k = 0; k < n; k++) {
        if (fabs(lu[k * n + k]) < SLAU_EPS) {
            return SLAU_ERR_SINGULAR;
        }
        for (size_t i = k + 1; i < n; i++) {
            lu[i * n + k] /= lu[k * n + k];
            double lik = lu[i * n + k];
            for (size_t j = k + 1; j < n; j++) {
                lu[i * n + j] -= lik * lu[k * n + j];
            }
        }
    }
    return SLAU_OK;
}

SlauStatus slau_lu_solve(const Matrix* LU, const double* b, double* x) {
    if (!b || !x) return SLAU_ERR_INVALID;
    SlauStatus st = slau_check_square_double(LU);
    if (st != SLAU_OK) return st;

    size_t n = LU->rows;
    const double* lu = (const double*)LU->data;
    double* y = (double*)malloc(n * sizeof(double));
    if (!y) return SLAU_ERR_ALLOC;

    for (size_t i = 0; i < n; i++) {
        double sum = b[i];
        for (size_t j = 0; j < i; j++) {
            sum -= lu[i * n + j] * y[j];
        }
        y[i] = sum;
    }

    for (size_t i = n; i-- > 0; ) {
        double sum = y[i];
        for (size_t j = i + 1; j < n; j++) {
            sum -= lu[i * n + j] * x[j];
        }
        if (fabs(lu[i * n + i]) < SLAU_EPS) {
            free(y);
            return SLAU_ERR_SINGULAR;
        }
        x[i] = sum / lu[i * n + i];
    }

    free(y);
    return SLAU_OK;
}

SlauStatus slau_fill_random_matrix(Matrix* A, int* seed, double min, double max) {
    SlauStatus st = slau_check_square_double(A);
    if (st != SLAU_OK) return st;
    if (!seed) return SLAU_ERR_INVALID;

    size_t n = A->rows;
    double* data = (double*)A->data;
    for (size_t i = 0; i < n * n; i++) {
        data[i] = slau_rand_uniform(seed, min, max);
    }
    return SLAU_OK;
}

SlauStatus slau_fill_random_vector(double* v, size_t n, int* seed, double min, double max) {
    if (!v || !seed) return SLAU_ERR_INVALID;
    for (size_t i = 0; i < n; i++) {
        v[i] = slau_rand_uniform(seed, min, max);
    }
    return SLAU_OK;
}

SlauStatus slau_fill_hilbert(Matrix* A) {
    SlauStatus st = slau_check_square_double(A);
    if (st != SLAU_OK) return st;
    size_t n = A->rows;
    double* data = (double*)A->data;
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < n; j++) {
            data[i * n + j] = 1.0 / (double)(i + j + 1);
        }
    }
    return SLAU_OK;
}

SlauStatus slau_matvec(const Matrix* A, const double* x, double* y) {
    if (!x || !y) return SLAU_ERR_INVALID;
    SlauStatus st = slau_check_square_double(A);
    if (st != SLAU_OK) return st;
    size_t n = A->rows;
    const double* data = (const double*)A->data;
    for (size_t i = 0; i < n; i++) {
        double sum = 0.0;
        for (size_t j = 0; j < n; j++) {
            sum += data[i * n + j] * x[j];
        }
        y[i] = sum;
    }
    return SLAU_OK;
}

double slau_norm2(const double* v, size_t n) {
    double sum = 0.0;
    for (size_t i = 0; i < n; i++) {
        sum += v[i] * v[i];
    }
    return sqrt(sum);
}

double slau_residual_norm(const Matrix* A, const double* x, const double* b) {
    if (!A || !x || !b) return -1.0;
    size_t n = A->rows;
    double* y = (double*)malloc(n * sizeof(double));
    if (!y) return -1.0;
    if (slau_matvec(A, x, y) != SLAU_OK) {
        free(y);
        return -1.0;
    }
    for (size_t i = 0; i < n; i++) {
        y[i] -= b[i];
    }
    double norm = slau_norm2(y, n);
    free(y);
    return norm;
}

double slau_relative_error(const double* x, const double* x_ref, size_t n) {
    double* diff = (double*)malloc(n * sizeof(double));
    if (!diff) return -1.0;
    for (size_t i = 0; i < n; i++) {
        diff[i] = x[i] - x_ref[i];
    }
    double num = slau_norm2(diff, n);
    double den = slau_norm2(x_ref, n);
    free(diff);
    if (den < SLAU_EPS) return num;
    return num / den;
}
