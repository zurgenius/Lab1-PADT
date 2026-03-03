#ifndef __TESTS_H_
#define __TESTS_H_

#include <stdbool.h>
#include "matrix.h"

typedef struct {
    int total;
    int passed;
    int failed;
} TestResults;

void tests_init(TestResults* results);
void tests_run_automatic(TestResults* results);
void tests_run_manual(TestResults* results);
void tests_print_results(TestResults* results);

#endif