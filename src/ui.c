#include "ui.h"
#include <string.h>

void ui_clear_screen(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

void ui_move_cursor(int row, int col) {
    printf("\033[%d;%dH", row, col);
    fflush(stdout);
}

void ui_hide_cursor(void) {
    printf("\033[?25l");
    fflush(stdout);
}

void ui_show_cursor(void) {
    printf("\033[?25h");
    fflush(stdout);
}

void ui_print_header(const char* title) {
    printf(UI_BG_BLUE UI_COLOR_WHITE);
    printf(" %-78s ", title);
    printf(UI_COLOR_RESET "\n");
}


void ui_draw_box(int row, int col, int width, int height, const char* title) {
    ui_move_cursor(row, col);
    printf("┌");
    for (int i = 0; i < width - 2; i++) printf("─");
    printf("┐\n");
    
    for (int i = 0; i < height - 2; i++) {
        ui_move_cursor(row + 1 + i, col);
        printf("│");
        ui_move_cursor(row + 1 + i, col + width - 1);
        printf("│\n");
    }
    
    ui_move_cursor(row + height - 1, col);
    printf("└");
    for (int i = 0; i < width - 2; i++) printf("─");
    printf("┘\n");

    if (title) {
        ui_move_cursor(row, col + 2);
        printf(" %s ", title);
    }
}

int ui_read_menu_choice(int max) {
    int choice = -1;
    while (choice < 0 || choice > max) {
        printf("> ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = -1;
        }
        if (choice >= 0 && choice <= max) {
            while (getchar() != '\n');
            break;
        }
        while (getchar() != '\n');
    }
    return choice;
}

int ui_read_int(const char* prompt, int min, int max) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1 && value >= min && value <= max) {
            while (getchar() != '\n');
            return value;
        }
        while (getchar() != '\n');
        printf(UI_COLOR_YELLOW "Введите число от %d до %d\n" UI_COLOR_RESET, min, max);
    }
}

bool ui_read_yes_no(const char* prompt) {
    char input[10];
    while (1) {
        printf("%s (y/n): ", prompt);
        if (scanf("%9s", input) == 1) {
            while (getchar() != '\n');
            if (input[0] == 'y' || input[0] == 'Y') {
                return true;
            }
            if (input[0] == 'n' || input[0] == 'N') {
                return false;
            }
        }
        printf(UI_COLOR_YELLOW "Введите 'y' или 'n'\n" UI_COLOR_RESET);
    }
}

void ui_wait_enter(void) {
    printf("\n" UI_COLOR_CYAN "Нажмите Enter для продолжения..." UI_COLOR_RESET);
    while (getchar() != '\n');
    getchar();
}