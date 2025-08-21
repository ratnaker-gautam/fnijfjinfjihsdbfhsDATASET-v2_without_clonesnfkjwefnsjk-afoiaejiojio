//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define PIXEL_SIZE 10
#define NUM_COLORS 16

int main() {
    srand(time(NULL));
    int screen[HEIGHT][WIDTH];
    int colors[NUM_COLORS][3] = {
        {0, 0, 0}, // black
        {255, 0, 0}, // red
        {0, 255, 0}, // green
        {0, 0, 255}, // blue
        {255, 255, 0}, // yellow
        {255, 0, 255}, // magenta
        {0, 255, 255}, // cyan
        {255, 128, 0}, // orange
        {128, 0, 255}, // purple
        {0, 128, 0}, // dark green
        {128, 0, 0}, // dark red
        {0, 128, 128}, // teal
        {128, 128, 0}, // olive
        {128, 0, 128}, // maroon
        {0, 128, 128}, // navy
        {255, 255, 255} // white
    };

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color = rand() % NUM_COLORS;
            screen[y][x] = color;
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int pixel_x = x * PIXEL_SIZE;
            int pixel_y = y * PIXEL_SIZE;
            int r = colors[screen[y][x]][0];
            int g = colors[screen[y][x]][1];
            int b = colors[screen[y][x]][2];
            printf("\033[38;2;%d;%d;%dm ", r, g, b);
            printf("\033[48;2;%d;%d;%dm ", r, g, b);
            printf("\033[0m");
        }
        printf("\n");
    }

    return 0;
}