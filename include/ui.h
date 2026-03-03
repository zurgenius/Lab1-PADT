#ifndef __UI_H_
#define __UI_H_

#include <stdio.h>
#include <stdbool.h>


#define UI_COLOR_RESET   "\033[0m"
#define UI_COLOR_RED     "\033[31m"
#define UI_COLOR_GREEN   "\033[32m"
#define UI_COLOR_YELLOW  "\033[33m"
#define UI_COLOR_BLUE    "\033[34m"
#define UI_COLOR_CYAN    "\033[36m"
#define UI_COLOR_WHITE   "\033[37m"
#define UI_BG_BLUE       "\033[44m"


void ui_clear_screen(void);
void ui_move_cursor(int row, int col);
void ui_hide_cursor(void);
void ui_show_cursor(void);


void ui_print_header(const char* title);
void ui_draw_box(int row, int col, int width, int height, const char* title);


int ui_read_menu_choice(int max);
int ui_read_int(const char* prompt, int min, int max);
bool ui_read_yes_no(const char* prompt);
void ui_wait_enter(void);

#endif