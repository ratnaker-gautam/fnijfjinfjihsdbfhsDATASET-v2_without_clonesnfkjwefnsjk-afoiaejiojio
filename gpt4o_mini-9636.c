//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 10
#define FRAME_COUNT 5

const char* frames[FRAME_COUNT] = {
    "    *         \n"
    "   ***        \n"
    "  *****       \n"
    " ********     \n"
    "**********    \n"
    " ********     \n"
    "  *****       \n"
    "   ***        \n"
    "    *         \n"
    "              \n",

    "   *          \n"
    "  ****        \n"
    " ********     \n"
    "**********    \n"
    "**********    \n"
    " ********     \n"
    "  ****        \n"
    "   *          \n"
    "              \n"
    "              \n",

    "              \n"
    "    **        \n"
    "   *****      \n"
    " *********    \n"
    "*************  \n"
    " *********    \n"
    "   *****      \n"
    "    **        \n"
    "              \n"
    "              \n",

    "              \n"
    "   *          \n"
    "  *****       \n"
    " ********     \n"
    "**********    \n"
    "**********    \n"
    " ********     \n"
    "  *****       \n"
    "   *          \n"
    "              \n",

    "              \n"
    "        *     \n"
    "      *****   \n"
    "    ********  \n"
    "   ********** \n"
    "    ********  \n"
    "      *****   \n"
    "        *     \n"
    "              \n"
    "              \n"
};

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear screen
}

void renderFrame(const char* frame) {
    printf("%s", frame);
}

int main() {
    while (1) {
        for (int i = 0; i < FRAME_COUNT; i++) {
            clearScreen();
            renderFrame(frames[i]);
            usleep(500000); // Sleep for 500ms
        }
    }

    return 0;
}