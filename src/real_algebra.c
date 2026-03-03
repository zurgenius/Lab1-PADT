#include <stdlib.h>
#include <stdio.h>
#include "algebra.h"
#include "real_algebra.h"

typedef double Real;

static void addReal(const void *arg1, const void *arg2, void *result) {
    *(Real*)result = *(const Real*)arg1 + *(const Real*)arg2;
}

static void multiplyReal(const void *arg1, const void *arg2, void *result) {
    *(Real*)result = *(const Real*)arg1 * *(const Real*)arg2;
}

static void printReal(const void *value) {
    printf("%10.3lf", *(const Real*)value);
}

AlgebraOperators* REAL_OPERATORS = NULL;

AlgebraOperators* getRealAlgebraOperations() {
    if (!REAL_OPERATORS) {
        REAL_OPERATORS = malloc(sizeof(AlgebraOperators));
        REAL_OPERATORS->elemSize = sizeof(Real);
        REAL_OPERATORS->addFn = addReal;
        REAL_OPERATORS->multiplyFn = multiplyReal;
        REAL_OPERATORS->printFn = printReal;
    }
    return REAL_OPERATORS;
}