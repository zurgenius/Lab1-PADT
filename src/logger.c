#include "logger.h"
#include <stdio.h>
#include <stdarg.h>
#include <time.h>

static LogLevel current_level = LOG_INFO;

static const char* level_names[] = { "DEBUG", "INFO", "WARN", "ERROR" };
static const char* level_colors[] = { 
    UI_COLOR_CYAN, 
    UI_COLOR_GREEN,   
    UI_COLOR_YELLOW,  
    UI_COLOR_RED     
};

void logger_init(LogLevel level) {
    current_level = level;
}

void logger_set_level(LogLevel level) {
    current_level = level;
}

void logger_log(LogLevel level, const char* fmt, ...) {
    if (level < current_level) return;

    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    char timebuf[20];
    strftime(timebuf, sizeof(timebuf), "%H:%M:%S", t);

    printf("%s[%s] [%s]%s ", level_colors[level], timebuf, level_names[level], UI_COLOR_RESET);

    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);

    printf("\n");
    fflush(stdout);
}