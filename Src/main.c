/**
 * @file main.c
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2026-11-27
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "ui.h" /* Includes Win32 Api*/
#include <stdarg.h>

const int StartWinWidth = 960;
const int StartWinLength = 960;

/**
 * @brief SerialPrint. Prints Text To CLI 
 * 
 * @param text Text To Be Printed to CLI
 * @param ...  
 * @return NULL
 */
//TODO Move Somewhere Proper
void SerialPrint(const char *text , ...)
{
    if (text == NULL) { return;}

    va_list args;
    va_start(args, text);
    vprintf(text , args);
    va_end(args);
}



int main()
{
    sb_window_t window = {0};

    if(!sb_window_create(&window , StartWinLength,StartWinWidth))
    {
        SerialPrint("Failed to Create Window (GetLastError=%lu)\n", GetLastError());
    }

    while(sb_window_poll(&window))
    {
        /* Proccess Event Handler*/

    }

    sb_window_destroy(&window);
    return 0;
}