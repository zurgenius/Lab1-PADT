#include <stdlib.h>
#include <stdio.h>
#include "algebra.h"
#include "complex_algebra.h"

typedef struct {
    double re;
    double im;
} Complex;

static void addComplex(const void *arg1, const void *arg2, void *result) {
    const Complex *a = (const Complex*)arg1;
    const Complex *b = (const Complex*)arg2;
    Complex *res = (Complex*)result;
    res->re = a->re + b->re;
    res->im = a->im + b->im;
}

static void multiplyComplex(const void *arg1, const void *arg2, void *result) {
    const Complex *a = (const Complex*)arg1;
    const Complex *b = (const Complex*)arg2;
    Complex *res = (Complex*)result;
    res->re = a->re * b->re - a->im * b->im;
    res->im = a->re * b->im + a->im * b->re;
}

static void printComplex(const void *value) {
    const Complex *c = (const Complex*)value;
    if (c->im >= 0)
        printf("%6.2f+%6.2fi", c->re, c->im);
    else
        printf("%6.2f-%6.2fi", c->re, -c->im);
}

AlgebraOperators* COMPLEX_OPERATORS = NULL;

AlgebraOperators* getComplexAlgebraOperations() {
    if (!COMPLEX_OPERATORS) {
        COMPLEX_OPERATORS = malloc(sizeof(AlgebraOperators));
        COMPLEX_OPERATORS->elemSize = sizeof(Complex);
        COMPLEX_OPERATORS->addFn = addComplex;
        COMPLEX_OPERATORS->multiplyFn = multiplyComplex;
        COMPLEX_OPERATORS->printFn = printComplex;
    }
    return COMPLEX_OPERATORS;
}