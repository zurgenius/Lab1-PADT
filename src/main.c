#include <stdlib.h>
#include <string.h>
#include "my_menu.h"
#include "ui.h"
#include "tests.h"
#include "experiments.h"

static void print_usage(const char* name) {
    printf("Usage: %s [--tests | --exp]\n", name);
}

int main(int argc, char** argv) {
    if (argc > 1) {
        if (strcmp(argv[1], "--tests") == 0) {
            TestResults results;
            tests_init(&results);
            tests_run_automatic(&results);
            tests_print_results(&results);
            return 0;
        }
        if (strcmp(argv[1], "--exp") == 0) {
            experiments_run_all();
            return 0;
        }
        print_usage(argv[0]);
        return 1;
    }

    ui_hide_cursor();
    run_app();
    atexit(ui_show_cursor);
    return 0;
}
