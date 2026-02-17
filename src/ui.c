#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "header.h"

static void printColoredMessage(const char *label, const char *color, const char *fmt, va_list args)
{
    printf("%s[%s] ", color, label);
    vprintf(fmt, args);
    printf("\033[0m\n");
}

void uiClearScreen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void uiBanner(const char *title)
{
    printf("\n\033[1;36m========================================\033[0m\n");
    printf("\033[1;36m %s\033[0m\n", title);
    printf("\033[1;36m========================================\033[0m\n");
}

void uiSection(const char *title)
{
    printf("\n\033[1;34m-- %s --\033[0m\n", title);
}

void uiInfof(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    printColoredMessage("INFO", "\033[0;36m", fmt, args);
    va_end(args);
}

void uiSuccessf(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    printColoredMessage("OK", "\033[0;32m", fmt, args);
    va_end(args);
}

void uiWarnf(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    printColoredMessage("WARN", "\033[0;33m", fmt, args);
    va_end(args);
}

void uiErrorf(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    printColoredMessage("ERROR", "\033[0;31m", fmt, args);
    va_end(args);
}
