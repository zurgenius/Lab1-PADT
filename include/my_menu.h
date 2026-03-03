#ifndef __MENU_H_
#define __MENU_H_

#include "logger.h"

typedef enum {
    MENU_CREATE_REAL_MATRIX,
    MENU_CREATE_COMPLEX_MATRIX,
    MENU_VIEW_MATRIX,
    MENU_DELETE_MATRIX,
    MENU_MATRIX_OPERATIONS,
    MENU_MATRIX_SUM,
    MENU_MATRIX_MULTIPLY,
    MENU_MATRIX_TRANSPOSE,
    MENU_RUN_TESTS,
    MENU_LOG_SETTINGS,
    MENU_EXIT
} MenuItem;

MenuItem menu_show_main(void);
MenuItem menu_show_operations(void);
LogLevel menu_show_log_settings(void);
void run_app(void);

#endif