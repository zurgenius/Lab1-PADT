#include "experiments.h"
#include "slau.h"
#include "real_algebra.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double now_sec(void) {
    return (double)clock() / (double)CLOCKS_PER_SEC;
}

static void csv_write_header(FILE* f) {
    fprintf(f, "section,n,k,method,time_sec,lu_decomp_sec,lu_solve_sec,lu_total_sec,rel_error,residual\n");
}

static void csv_write_row(FILE* f, const char* section, int n, int k, const char* method,
                          double time_sec, double lu_decomp_sec, double lu_solve_sec,
                          double lu_total_sec, double rel_error, double residual) {
    fprintf(f, "%s,%d,%d,%s,%.6f,%.6f,%.6f,%.6f,%.6e,%.6e\n",
            section, n, k, method, time_sec, lu_decomp_sec, lu_solve_sec,
            lu_total_sec, rel_error, residual);
}

static void experiment_41(FILE* csv) {
    int sizes[] = {100, 200, 500, 1000};
    int seed = 12345;

    printf("\n## 4.1 Сравнение времени решения одной системы\n\n");
    printf("| n | Gauss | Gauss(pivot) | LU decomp | LU solve | LU total |\n");
    printf("|---:|------:|-------------:|----------:|---------:|---------:|\n");

    for (size_t s = 0; s < sizeof(sizes) / sizeof(sizes[0]); s++) {
        int n = sizes[s];
        Matrix* A = matrix_create(n, n, getRealAlgebraOperations());
        if (!A) {
            LOG_ERROR("Matrix allocation failed for n=%d", n);
            continue;
        }

        double* b = (double*)malloc(n * sizeof(double));
        double* x = (double*)malloc(n * sizeof(double));
        if (!b || !x) {
            matrix_destroy(A);
            free(b);
            free(x);
            LOG_ERROR("Vector allocation failed for n=%d", n);
            continue;
        }

        slau_fill_random_matrix(A, &seed, -1.0, 1.0);
        slau_fill_random_vector(b, n, &seed, -1.0, 1.0);

        double t0, t1;
        double t_gauss = -1.0, t_gauss_p = -1.0;
        double t_lu_dec = -1.0, t_lu_solve = -1.0, t_lu_total = -1.0;

        t0 = now_sec();
        if (slau_gauss(A, b, x, false) == SLAU_OK) {
            t1 = now_sec();
            t_gauss = t1 - t0;
        }

        t0 = now_sec();
        if (slau_gauss(A, b, x, true) == SLAU_OK) {
            t1 = now_sec();
            t_gauss_p = t1 - t0;
        }

        Matrix* LU = matrix_create(n, n, getRealAlgebraOperations());
        if (LU) {
            t0 = now_sec();
            if (slau_lu_decompose(A, LU) == SLAU_OK) {
                t1 = now_sec();
                t_lu_dec = t1 - t0;

                t0 = now_sec();
                if (slau_lu_solve(LU, b, x) == SLAU_OK) {
                    t1 = now_sec();
                    t_lu_solve = t1 - t0;
                    t_lu_total = t_lu_dec + t_lu_solve;
                }
            }
            matrix_destroy(LU);
        }

        printf("| %d | %.6f | %.6f | %.6f | %.6f | %.6f |\n",
               n, t_gauss, t_gauss_p, t_lu_dec, t_lu_solve, t_lu_total);

        csv_write_row(csv, "4.1", n, 0, "gauss", t_gauss, 0, 0, 0, 0, 0);
        csv_write_row(csv, "4.1", n, 0, "gauss_pivot", t_gauss_p, 0, 0, 0, 0, 0);
        csv_write_row(csv, "4.1", n, 0, "lu", 0, t_lu_dec, t_lu_solve, t_lu_total, 0, 0);

        matrix_destroy(A);
        free(b);
        free(x);
    }
}

static void experiment_42(FILE* csv) {
    int n = 500;
    int ks[] = {1, 10, 100};
    int seed = 67890;

    printf("\n## 4.2 Экономия времени при множественных правых частях\n\n");
    printf("| k | Gauss(pivot) total | LU decomp | LU solve total | LU total |\n");
    printf("|---:|-------------------:|----------:|---------------:|---------:|\n");

    Matrix* A = matrix_create(n, n, getRealAlgebraOperations());
    if (!A) {
        LOG_ERROR("Matrix allocation failed for n=%d", n);
        return;
    }
    slau_fill_random_matrix(A, &seed, -1.0, 1.0);

    for (size_t i = 0; i < sizeof(ks) / sizeof(ks[0]); i++) {
        int k = ks[i];
        double t_gauss_total = 0.0;
        double t_lu_dec = 0.0, t_lu_solve_total = 0.0, t_lu_total = 0.0;

        Matrix* LU = matrix_create(n, n, getRealAlgebraOperations());
        if (!LU) {
            LOG_ERROR("LU allocation failed for n=%d", n);
            continue;
        }

        double t0 = now_sec();
        if (slau_lu_decompose(A, LU) != SLAU_OK) {
            matrix_destroy(LU);
            LOG_ERROR("LU decomposition failed for n=%d", n);
            continue;
        }
        double t1 = now_sec();
        t_lu_dec = t1 - t0;

        for (int r = 0; r < k; r++) {
            double* b = (double*)malloc(n * sizeof(double));
            double* x = (double*)malloc(n * sizeof(double));
            if (!b || !x) {
                free(b);
                free(x);
                LOG_ERROR("Vector allocation failed for n=%d", n);
                break;
            }
            slau_fill_random_vector(b, n, &seed, -1.0, 1.0);

            t0 = now_sec();
            slau_gauss(A, b, x, true);
            t1 = now_sec();
            t_gauss_total += (t1 - t0);

            t0 = now_sec();
            slau_lu_solve(LU, b, x);
            t1 = now_sec();
            t_lu_solve_total += (t1 - t0);

            free(b);
            free(x);
        }

        t_lu_total = t_lu_dec + t_lu_solve_total;
        printf("| %d | %.6f | %.6f | %.6f | %.6f |\n",
               k, t_gauss_total, t_lu_dec, t_lu_solve_total, t_lu_total);

        csv_write_row(csv, "4.2", n, k, "gauss_pivot_total", t_gauss_total, 0, 0, 0, 0, 0);
        csv_write_row(csv, "4.2", n, k, "lu", 0, t_lu_dec, t_lu_solve_total, t_lu_total, 0, 0);

        matrix_destroy(LU);
    }

    matrix_destroy(A);
}

static void experiment_43(FILE* csv) {
    int sizes[] = {5, 10, 15};

    printf("\n## 4.3 Проверка точности на матрицах Гильберта\n\n");
    printf("| n | method | rel_error | residual |\n");
    printf("|---:|--------|-----------:|---------:|\n");

    for (size_t s = 0; s < sizeof(sizes) / sizeof(sizes[0]); s++) {
        int n = sizes[s];
        Matrix* H = matrix_create(n, n, getRealAlgebraOperations());
        if (!H) {
            LOG_ERROR("Matrix allocation failed for n=%d", n);
            continue;
        }
        slau_fill_hilbert(H);

        double* x_true = (double*)malloc(n * sizeof(double));
        double* b = (double*)malloc(n * sizeof(double));
        double* x = (double*)malloc(n * sizeof(double));
        if (!x_true || !b || !x) {
            matrix_destroy(H);
            free(x_true);
            free(b);
            free(x);
            LOG_ERROR("Vector allocation failed for n=%d", n);
            continue;
        }

        for (int i = 0; i < n; i++) x_true[i] = 1.0;
        slau_matvec(H, x_true, b);

        if (slau_gauss(H, b, x, false) == SLAU_OK) {
            double rel = slau_relative_error(x, x_true, n);
            double res = slau_residual_norm(H, x, b);
            printf("| %d | gauss | %.6e | %.6e |\n", n, rel, res);
            csv_write_row(csv, "4.3", n, 0, "gauss", 0, 0, 0, 0, rel, res);
        }

        if (slau_gauss(H, b, x, true) == SLAU_OK) {
            double rel = slau_relative_error(x, x_true, n);
            double res = slau_residual_norm(H, x, b);
            printf("| %d | gauss_pivot | %.6e | %.6e |\n", n, rel, res);
            csv_write_row(csv, "4.3", n, 0, "gauss_pivot", 0, 0, 0, 0, rel, res);
        }

        Matrix* LU = matrix_create(n, n, getRealAlgebraOperations());
        if (LU && slau_lu_decompose(H, LU) == SLAU_OK && slau_lu_solve(LU, b, x) == SLAU_OK) {
            double rel = slau_relative_error(x, x_true, n);
            double res = slau_residual_norm(H, x, b);
            printf("| %d | lu | %.6e | %.6e |\n", n, rel, res);
            csv_write_row(csv, "4.3", n, 0, "lu", 0, 0, 0, 0, rel, res);
        }
        if (LU) matrix_destroy(LU);

        matrix_destroy(H);
        free(x_true);
        free(b);
        free(x);
    }
}

void experiments_run_all(void) {
    FILE* csv = fopen("results.csv", "w");
    if (!csv) {
        LOG_ERROR("Cannot открыть results.csv для записи");
        return;
    }
    csv_write_header(csv);

    printf("\n# Эксперименты по СЛАУ (Гаусс и LU)\n");
    experiment_41(csv);
    experiment_42(csv);
    experiment_43(csv);

    fclose(csv);
    printf("\nCSV сохранен: results.csv\n");
}
