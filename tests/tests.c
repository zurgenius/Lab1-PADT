#include "tests.h"
#include "ui.h"
#include "logger.h"
#include "real_algebra.h"
#include "complex_algebra.h"
#include "slau.h"
#include <string.h>
#include <math.h>

void tests_init(TestResults* results) {
    results->total = 0;
    results->passed = 0;
    results->failed = 0;
}

static void test_report(TestResults* results, const char* name, bool passed) {
    results->total++;
    if (passed) {
        results->passed++;
        printf(UI_COLOR_GREEN "  [PASS] %s\n" UI_COLOR_RESET, name);
        LOG_DEBUG("Test passed: %s", name);
    } else {
        results->failed++;
        printf(UI_COLOR_RED "  [FAIL] %s\n" UI_COLOR_RESET, name);
        LOG_ERROR("Test failed: %s", name);
    }
}

static void test_matrix_create(TestResults* results) {
    AlgebraOperators* ops = getRealAlgebraOperations();
    Matrix* m = matrix_create(3, 3, ops);
    test_report(results, "Matrix create (3x3)", m != NULL && m->rows == 3 && m->cols == 3);
    matrix_destroy(m);
    
    m = matrix_create(0, 3, ops);
    test_report(results, "Matrix create (invalid rows)", m == NULL);
}

static void test_matrix_add(TestResults* results) {
    const AlgebraOperators* ops = getRealAlgebraOperations();
    Matrix* a = matrix_create(2, 2, ops);
    Matrix* b = matrix_create(2, 2, ops);
    
    double val1 = 1.0, val2 = 2.0;
    for (size_t i = 0; i < 2; i++)
        for (size_t j = 0; j < 2; j++) {
            matrix_set(a, i, j, &val1);
            matrix_set(b, i, j, &val2);
        }
    
    Matrix* sum = matrix_add(a, b);
    bool passed = (sum != NULL);
    if (sum) {
        for (size_t i = 0; i < 2; i++)
            for (size_t j = 0; j < 2; j++) {
                double* elem = matrix_get(sum, i, j);
                if (fabs(*elem - 3.0) > 1e-6) passed = false;
            }
    }
    
    test_report(results, "Matrix add (2x2)", passed);
    
    matrix_destroy(a);
    matrix_destroy(b);
    if (sum) matrix_destroy(sum);
}

static void test_matrix_multiply(TestResults* results) {
    const AlgebraOperators* ops = getRealAlgebraOperations();
    Matrix* a = matrix_create(2, 3, ops);
    Matrix* b = matrix_create(3, 2, ops);
    
    double val = 1.0;
    for (size_t i = 0; i < 2; i++)
        for (size_t j = 0; j < 3; j++)
            matrix_set(a, i, j, &val);
    
    for (size_t i = 0; i < 3; i++)
        for (size_t j = 0; j < 2; j++)
            matrix_set(b, i, j, &val);
    
    Matrix* prod = matrix_multiply(a, b);
    bool passed = (prod != NULL && prod->rows == 2 && prod->cols == 2);
    
    test_report(results, "Matrix multiply (2x3 * 3x2)", passed);
    
    matrix_destroy(a);
    matrix_destroy(b);
    if (prod) matrix_destroy(prod);
}

static void test_matrix_transpose(TestResults* results) {
    const AlgebraOperators* ops = getRealAlgebraOperations();
    Matrix* m = matrix_create(2, 3, ops);
    
    double val = 1.0;
    for (size_t i = 0; i < 2; i++)
        for (size_t j = 0; j < 3; j++) {
            matrix_set(m, i, j, &val);
            val += 1.0;
        }
    
    Matrix* t = matrix_transpose(m);
    bool passed = (t != NULL && t->rows == 3 && t->cols == 2);
    
    test_report(results, "Matrix transpose (2x3 -> 3x2)", passed);
    
    matrix_destroy(m);
    if (t) matrix_destroy(t);
}

static void test_type_safety(TestResults* results) {
    const AlgebraOperators* real = getRealAlgebraOperations();
    const AlgebraOperators* complex = getComplexAlgebraOperations();
    
    Matrix* a = matrix_create(2, 2, real);
    Matrix* b = matrix_create(2, 2, complex);
    
    Matrix* sum = matrix_add(a, b);
    test_report(results, "Type safety (real + complex should fail)", sum == NULL);
    
    matrix_destroy(a);
    matrix_destroy(b);
}

static void test_gauss_simple(TestResults* results) {
    const AlgebraOperators* ops = getRealAlgebraOperations();
    Matrix* A = matrix_create(2, 2, ops);
    double a00 = 2.0, a01 = 1.0, a10 = 5.0, a11 = 7.0;
    matrix_set(A, 0, 0, &a00);
    matrix_set(A, 0, 1, &a01);
    matrix_set(A, 1, 0, &a10);
    matrix_set(A, 1, 1, &a11);

    double b[] = {11.0, 13.0};
    double x[2] = {0.0, 0.0};

    SlauStatus st = slau_gauss(A, b, x, false);
    bool passed = (st == SLAU_OK &&
                   fabs(x[0] - 64.0 / 9.0) < 1e-6 &&
                   fabs(x[1] + 29.0 / 9.0) < 1e-6);
    test_report(results, "Gauss simple system", passed);
    matrix_destroy(A);
}

static void test_gauss_pivot(TestResults* results) {
    const AlgebraOperators* ops = getRealAlgebraOperations();
    Matrix* A = matrix_create(2, 2, ops);
    double a00 = 0.0, a01 = 1.0, a10 = 1.0, a11 = 1.0;
    matrix_set(A, 0, 0, &a00);
    matrix_set(A, 0, 1, &a01);
    matrix_set(A, 1, 0, &a10);
    matrix_set(A, 1, 1, &a11);

    double b[] = {1.0, 2.0};
    double x[2] = {0.0, 0.0};

    SlauStatus st = slau_gauss(A, b, x, true);
    bool passed = (st == SLAU_OK &&
                   fabs(x[0] - 1.0) < 1e-6 &&
                   fabs(x[1] - 1.0) < 1e-6);
    test_report(results, "Gauss with pivoting", passed);
    matrix_destroy(A);
}

static void test_lu_solve(TestResults* results) {
    const AlgebraOperators* ops = getRealAlgebraOperations();
    Matrix* A = matrix_create(2, 2, ops);
    double a00 = 4.0, a01 = 3.0, a10 = 6.0, a11 = 3.0;
    matrix_set(A, 0, 0, &a00);
    matrix_set(A, 0, 1, &a01);
    matrix_set(A, 1, 0, &a10);
    matrix_set(A, 1, 1, &a11);

    Matrix* LU = matrix_create(2, 2, ops);
    double b[] = {10.0, 12.0};
    double x[2] = {0.0, 0.0};

    SlauStatus st = slau_lu_decompose(A, LU);
    if (st == SLAU_OK) {
        st = slau_lu_solve(LU, b, x);
    }
    bool passed = (st == SLAU_OK &&
                   fabs(x[0] - 1.0) < 1e-6 &&
                   fabs(x[1] - 2.0) < 1e-6);
    test_report(results, "LU decomposition + solve", passed);

    matrix_destroy(A);
    matrix_destroy(LU);
}

static void test_residual_norm(TestResults* results) {
    const AlgebraOperators* ops = getRealAlgebraOperations();
    Matrix* A = matrix_create(2, 2, ops);
    double a00 = 1.0, a01 = 0.0, a10 = 0.0, a11 = 1.0;
    matrix_set(A, 0, 0, &a00);
    matrix_set(A, 0, 1, &a01);
    matrix_set(A, 1, 0, &a10);
    matrix_set(A, 1, 1, &a11);

    double x[] = {1.0, 2.0};
    double b[] = {1.0, 2.0};
    double res = slau_residual_norm(A, x, b);
    test_report(results, "Residual norm (identity)", fabs(res) < 1e-12);
    matrix_destroy(A);
}

void tests_run_automatic(TestResults* results) {
    printf(UI_COLOR_CYAN "\n=== АВТОМАТИЧЕСКИЕ ТЕСТЫ ===\n" UI_COLOR_RESET);
    
    test_matrix_create(results);
    test_matrix_add(results);
    test_matrix_multiply(results);
    test_matrix_transpose(results);
    test_type_safety(results);
    test_gauss_simple(results);
    test_gauss_pivot(results);
    test_lu_solve(results);
    test_residual_norm(results);
}

void tests_run_manual(TestResults* results) {
    printf(UI_COLOR_CYAN "\n=== РУЧНЫЕ ТЕСТЫ ===\n" UI_COLOR_RESET);
    
    const AlgebraOperators* ops = getRealAlgebraOperations();
    int rows = ui_read_int("Введите количество строк: ", 1, 10);
    int cols = ui_read_int("Введите количество столбцов: ", 1, 10);
    
    Matrix* m = matrix_create(rows, cols, ops);
    if (!m) {
        test_report(results, "Manual matrix create", false);
        return;
    }
    
    matrix_fill_manual(m);
    printf("\nВведённая матрица:\n");
    matrix_print(m);
    
    test_report(results, "Manual matrix input", true);
    
    Matrix* t = matrix_transpose(m);
    if (t) {
        printf("\nТранспонированная матрица:\n");
        matrix_print(t);
        test_report(results, "Manual transpose", true);
        matrix_destroy(t);
    }
    
    matrix_destroy(m);
}

void tests_print_results(TestResults* results) {
    printf(UI_COLOR_CYAN "\n=== РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ ===\n" UI_COLOR_RESET);
    printf("  Всего тестов:  %d\n", results->total);
    printf(UI_COLOR_GREEN "  Пройдено:      %d\n" UI_COLOR_RESET, results->passed);
    printf(UI_COLOR_RED "  Не пройдено:   %d\n" UI_COLOR_RESET, results->failed);
    
    if (results->failed == 0) {
        printf(UI_COLOR_GREEN "\n  ✓ Все тесты пройдены!\n" UI_COLOR_RESET);
    } else {
        printf(UI_COLOR_RED "\n  ✗ Есть неудачные тесты!\n" UI_COLOR_RESET);
    }
    
    LOG_INFO("Tests completed: %d/%d passed", results->passed, results->total);
}
