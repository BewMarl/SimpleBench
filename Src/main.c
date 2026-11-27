#include <stdio.h>

#include "ui.h"

/**
 * @brief Starts and runs the SimpleBench UI.
 * @returns Process exit status.
 */
int main(void)
{
    if (!ui_create_window()) {
        fputs("Failed to create window.\n", stderr);
        return 1;
    }

    while (ui_poll()) {
    }

    ui_destroy();
    return 0;
}
