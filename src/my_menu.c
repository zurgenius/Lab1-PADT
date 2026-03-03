#include "my_menu.h"
#include "ui.h"
#include "matrix.h"
#include "real_algebra.h"
#include "complex_algebra.h"
#include "tests.h"
#include <stdio.h>
#include <string.h>

#define MAX_MATRICES 10

static Matrix* matrix_array[MAX_MATRICES];
static int matrix_count = 0;

static void print_matrix_list(void) {
    printf(UI_COLOR_CYAN "\n=== ДОСТУПНЫЕ МАТРИЦЫ ===\n" UI_COLOR_RESET);
    if (matrix_count == 0) {
        printf("  (нет созданных матриц)\n");
        return;
    }
    for (int i = 0; i < matrix_count; i++) {
        Matrix* m = matrix_array[i];
        printf("  [%d] Матрица %zux%zu\n", i, m->rows, m->cols);
    }
    printf("\n");
}

static int select_matrix_index(const char* prompt) {
    print_matrix_list();
    if (matrix_count == 0) {
        LOG_ERROR("Нет созданных матриц!");
        return -1;
    }
    return ui_read_int(prompt, 0, matrix_count - 1);
}

static void create_matrix_flow(const AlgebraOperators* ops, const char* type_name) {
    ui_clear_screen();
    ui_print_header("СОЗДАНИЕ МАТРИЦЫ");
    
    printf(UI_COLOR_CYAN "\nТип: %s\n" UI_COLOR_RESET, type_name);
    
    if (matrix_count >= MAX_MATRICES) {
        LOG_ERROR("Достигнут лимит матриц (максимум 10)!");
        ui_wait_enter();
        return;
    }
    
    int rows = ui_read_int("Введите количество строк (1-20): ", 1, 20);
    int cols = ui_read_int("Введите количество столбцов (1-20): ", 1, 20);
    
    Matrix* m = matrix_create(rows, cols, ops);
    if (!m) {
        LOG_ERROR("Не удалось создать матрицу!");
        return;
    }
    
    printf("\n" UI_COLOR_CYAN "Способ заполнения:\n" UI_COLOR_RESET);
    printf("  1. Случайные значения\n");
    printf("  2. Вручную\n");
    int fill_choice = ui_read_int("Ваш выбор: ", 1, 2);
    
    if (fill_choice == 1) {
        int seed = ui_read_int("Введите seed для генератора: ", 0, 10000);
        matrix_fill_random(m, seed);
    } else {
        matrix_fill_manual(m);
    }
    
    matrix_array[matrix_count++] = m;
    LOG_INFO("Матрица создана!");
    matrix_print(m);
    
    ui_wait_enter();
}

static void view_matrix_flow(void) {
    ui_clear_screen();
    ui_print_header("ПРОСМОТР МАТРИЦЫ");
    
    int idx = select_matrix_index("Выберите матрицу для просмотра: ");
    if (idx < 0) {
        ui_wait_enter();
        return;
    }
    
    Matrix* m = matrix_array[idx];
    if (m) {
        matrix_print(m);
    }
    
    ui_wait_enter();
}

static void delete_matrix_flow(void) {
    ui_clear_screen();
    ui_print_header("УДАЛЕНИЕ МАТРИЦЫ");
    
    int idx = select_matrix_index("Выберите матрицу для удаления: ");
    if (idx < 0) {
        ui_wait_enter();
        return;
    }
    
    printf("Вы уверены, что хотите удалить матрицу [%d]? ", idx);
    if (ui_read_yes_no("Удалить")) {
        matrix_destroy(matrix_array[idx]);
        
        for (int i = idx; i < matrix_count - 1; i++) {
            matrix_array[i] = matrix_array[i + 1];
        }
        matrix_array[--matrix_count] = NULL;
        
        LOG_INFO("Матрица удалена!");
    } else {
        LOG_ERROR("Удаление отменено");
    }
    
    ui_wait_enter();
}

static void operation_add_flow(void) {
    ui_clear_screen();
    ui_print_header("СЛОЖЕНИЕ МАТРИЦ");
    
    printf("Выберите первую матрицу:\n");
    int idx1 = select_matrix_index("Индекс первой матрицы: ");
    if (idx1 < 0) { ui_wait_enter(); return; }
    
    printf("Выберите вторую матрицу:\n");
    int idx2 = select_matrix_index("Индекс второй матрицы: ");
    if (idx2 < 0) { ui_wait_enter(); return; }
    
    Matrix* result = matrix_add(matrix_array[idx1], matrix_array[idx2]);
    if (result) {
        LOG_INFO("Сложение выполнено успешно!");
        matrix_print(result);
        
        if (matrix_count < MAX_MATRICES && ui_read_yes_no("Сохранить результат?")) {
            matrix_array[matrix_count++] = result;
        } else {
            matrix_destroy(result);
        }
    } else {
        LOG_ERROR("Ошибка при сложении матриц!");
    }
    
    ui_wait_enter();
}

static void operation_multiply_flow(void) {
    ui_clear_screen();
    ui_print_header("УМНОЖЕНИЕ МАТРИЦ");
    
    printf("Выберите первую матрицу:\n");
    int idx1 = select_matrix_index("Индекс первой матрицы: ");
    if (idx1 < 0) { ui_wait_enter(); return; }
    
    printf("Выберите вторую матрицу:\n");
    int idx2 = select_matrix_index("Индекс второй матрицы: ");
    if (idx2 < 0) { ui_wait_enter(); return; }
    
    Matrix* result = matrix_multiply(matrix_array[idx1], matrix_array[idx2]);
    if (result) {
        LOG_INFO("Умножение выполнено успешно!");
        matrix_print(result);
        
        if (matrix_count < MAX_MATRICES && ui_read_yes_no("Сохранить результат?")) {
            matrix_array[matrix_count++] = result;
        } else {
            matrix_destroy(result);
        }
    } else {
        LOG_ERROR("Ошибка при умножении матриц!");
    }
    
    ui_wait_enter();
}

static void operation_transpose_flow(void) {
    ui_clear_screen();
    ui_print_header("ТРАНСПОНИРОВАНИЕ МАТРИЦЫ");
    
    int idx = select_matrix_index("Выберите матрицу: ");
    if (idx < 0) { ui_wait_enter(); return; }
    
    printf("Исходная матрица:\n");
    matrix_print(matrix_array[idx]);
    
    Matrix* result = matrix_transpose(matrix_array[idx]);
    if (result) {
        LOG_INFO("Транспонирование выполнено успешно!");
        printf("Транспонированная матрица:\n");
        matrix_print(result);
        
        if (matrix_count < MAX_MATRICES && ui_read_yes_no("Сохранить результат?")) {
            matrix_array[matrix_count++] = result;
        } else {
            matrix_destroy(result);
        }
    } else {
        LOG_ERROR("Ошибка при транспонировании!");
    }
    
    ui_wait_enter();
}

static void tests_flow(void) {
    ui_clear_screen();
    ui_print_header("ТЕСТИРОВАНИЕ");
    
    printf(UI_COLOR_CYAN "\nВЫБЕРИТЕ РЕЖИМ ТЕСТИРОВАНИЯ:\n" UI_COLOR_RESET);
    printf("  1. Автоматические тесты\n");
    printf("  2. Ручные тесты\n");
    printf("  3. Все тесты\n");
    printf("  0. Назад\n");
    
    int choice = ui_read_int("\nВаш выбор: ", 0, 3);
    
    TestResults results;
    tests_init(&results);
    
    switch (choice) {
        case 1: tests_run_automatic(&results); break;
        case 2: tests_run_manual(&results); break;
        case 3:
            tests_run_automatic(&results);
            tests_run_manual(&results);
            break;
        default: return;
    }
    
    tests_print_results(&results);
    ui_wait_enter();
}

MenuItem menu_show_main(void) {
    ui_clear_screen();
    ui_print_header("MATRIX LAB v1.0 (Вариант 13)");
    
    printf(UI_COLOR_CYAN "\nМЕНЮ:\n" UI_COLOR_RESET);
    printf("  1. Создать матрицу (вещественные)\n");
    printf("  2. Создать матрицу (комплексные)\n");
    printf("  3. Просмотреть матрицу\n");
    printf("  4. Удалить матрицу\n");
    printf("  5. Операции с матрицами\n");
    printf("  6. Запустить тесты\n");
    printf("  7. Настройки логирования\n");
    printf("  0. Выход\n");
    
    int choice = ui_read_int("\nВаш выбор: ", 0, 7);
    
    switch (choice) {
        case 1: return MENU_CREATE_REAL_MATRIX;
        case 2: return MENU_CREATE_COMPLEX_MATRIX;
        case 3: return MENU_VIEW_MATRIX;
        case 4: return MENU_DELETE_MATRIX;
        case 5: return MENU_MATRIX_OPERATIONS;
        case 6: return MENU_RUN_TESTS;
        case 7: return MENU_LOG_SETTINGS;
        default: return MENU_EXIT;
    }
}

MenuItem menu_show_operations(void) {
    ui_clear_screen();
    ui_print_header("ОПЕРАЦИИ С МАТРИЦАМИ");
    
    printf(UI_COLOR_CYAN "\nВЫБЕРИТЕ ОПЕРАЦИЮ:\n" UI_COLOR_RESET);
    printf("  1. Сложение матриц\n");
    printf("  2. Умножение матриц\n");
    printf("  3. Транспонирование\n");
    printf("  0. Назад\n");
    
    int choice = ui_read_int("\nВаш выбор: ", 0, 3);
    
    switch (choice) {
        case 1: return MENU_MATRIX_SUM;
        case 2: return MENU_MATRIX_MULTIPLY;
        case 3: return MENU_MATRIX_TRANSPOSE;
        default: return MENU_EXIT;
    }
}

LogLevel menu_show_log_settings(void) {
    ui_clear_screen();
    ui_print_header("НАСТРОЙКИ ЛОГИРОВАНИЯ");
    
    printf(UI_COLOR_CYAN "\nУРОВЕНЬ ЛОГИРОВАНИЯ:\n" UI_COLOR_RESET);
    printf("  1. DEBUG (все сообщения)\n");
    printf("  2. INFO (стандартный)\n");
    printf("  3. WARN (только предупреждения и ошибки)\n");
    printf("  4. ERROR (только ошибки)\n");
    printf("  0. Назад\n");
    
    int choice = ui_read_int("\nВаш выбор: ", 0, 4);
    
    switch (choice) {
        case 1: return LOG_DEBUG;
        case 2: return LOG_INFO;
        case 3: return LOG_WARN;
        case 4: return LOG_ERROR;
        default: return LOG_INFO;
    }
}

void run_app(void) {
    logger_init(LOG_INFO);
    LOG_INFO("Приложение запущено");
    
    for (int i = 0; i < MAX_MATRICES; i++) {
        matrix_array[i] = NULL;
    }
    matrix_count = 0;
    
    int running = 1;
    while (running) {
        MenuItem item = menu_show_main();
        
        switch (item) {
            case MENU_CREATE_REAL_MATRIX:
                create_matrix_flow(getRealAlgebraOperations(), "Вещественные числа (double)");
                break;
                
            case MENU_CREATE_COMPLEX_MATRIX:
                create_matrix_flow(getComplexAlgebraOperations(), "Комплексные числа");
                break;
                
            case MENU_VIEW_MATRIX:
                view_matrix_flow();
                break;
                
            case MENU_DELETE_MATRIX:
                delete_matrix_flow();
                break;
                
            case MENU_MATRIX_OPERATIONS: {
                ui_clear_screen();
                ui_print_header("ОПЕРАЦИИ С МАТРИЦАМИ");
                printf(UI_COLOR_CYAN "\nВЫБЕРИТЕ ОПЕРАЦИЮ:\n" UI_COLOR_RESET);
                printf("  1. Сложение матриц\n");
                printf("  2. Умножение матриц\n");
                printf("  3. Транспонирование\n");
                printf("  0. Назад\n");
                
                int op = ui_read_int("\nВаш выбор: ", 0, 3);
                
                switch (op) {
                    case 1: operation_add_flow(); break;
                    case 2: operation_multiply_flow(); break;
                    case 3: operation_transpose_flow(); break;
                }
                break;
            }
                
            case MENU_RUN_TESTS:
                tests_flow();
                break;
                
            case MENU_LOG_SETTINGS: {
                LOG_INFO("Открыты настройки логирования");
                LogLevel new_level = menu_show_log_settings();
                logger_set_level(new_level);
                LOG_INFO("Уровень логирования изменён");
                ui_wait_enter();
                break;
            }
                
            case MENU_EXIT:
                LOG_INFO("Приложение завершено");
                
                for (int i = 0; i < matrix_count; i++) {
                    if (matrix_array[i]) {
                        matrix_destroy(matrix_array[i]);
                    }
                }
                
                running = 0;
                break;
        }
    }
}