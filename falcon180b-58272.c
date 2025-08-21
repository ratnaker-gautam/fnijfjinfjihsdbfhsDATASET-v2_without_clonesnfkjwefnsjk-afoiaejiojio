//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define PIXEL_SIZE 4 // Size of each pixel in characters
#define NUM_COLORS 8 // Number of colors in the palette

enum {
    BLACK = 0,
    RED,
    GREEN,
    YELLOW,
    BLUE,
    MAGENTA,
    CYAN,
    WHITE
};

void init_palette() {
    printf("\33[48;5;%dm ", BLACK);
    printf("\33[48;5;%dm ", RED);
    printf("\33[48;5;%dm ", GREEN);
    printf("\33[48;5;%dm ", YELLOW);
    printf("\33[48;5;%dm ", BLUE);
    printf("\33[48;5;%dm ", MAGENTA);
    printf("\33[48;5;%dm ", CYAN);
    printf("\33[48;5;%dm ", WHITE);
}

void print_pixel(int x, int y, int color) {
    printf("\33[48;5;%dm ", color);
}

int main() {
    srand(time(NULL));

    init_palette();

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int color = rand() % NUM_COLORS;
            print_pixel(x * PIXEL_SIZE, y * PIXEL_SIZE, color);
        }
        printf("\n");
    }

    return 0;
}