/**
 * @file main.c
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-11-27
 *
 * @copyright Copyright (c) 2026
 */
#include "ui.h"
#include <stdarg.h>
#include <stdio.h>

/**
 * @brief Prints a formatted message to the console.
 * @param text Format string to print.
 * @param ... Values referenced by the format string.
 * @returns None.
 */
//TODO Move Somewhere Proper
void SerialPrint(const char *text, ...)
{
    if (text == NULL) { return; }

    va_list args;
    va_start(args, text);
    vprintf(text, args);
    va_end(args);
}

/**
 * @brief Creates and runs the SimpleBench UI.
 * @returns Process exit status.
 */
int main()
{
    if (!ui_create_window())
    {
        SerialPrint("Failed to Create Window\n");
    }

    while (ui_poll())
    {
        /* Proccess Event Handler*/
    }

    ui_destroy();
    return 0;
}
