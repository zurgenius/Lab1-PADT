#include <stdlib.h>
#include "my_menu.h"
#include "ui.h"
int main() {
    ui_hide_cursor();
    run_app();
    atexit(ui_show_cursor);
    return 0;
}