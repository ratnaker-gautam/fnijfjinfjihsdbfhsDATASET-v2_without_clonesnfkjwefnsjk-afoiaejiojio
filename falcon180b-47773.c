//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define NUM_COLORS 8

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color colors[NUM_COLORS] = {
    {255, 0, 0},
    {0, 255, 0},
    {0, 0, 255},
    {255, 255, 0},
    {255, 0, 255},
    {0, 255, 255},
    {255, 0, 0},
    {0, 0, 0}
};

void draw_pixel(int x, int y, Color color) {
    printf("\033[38;2;%d;%d;%dm ", color.r, color.g, color.b);
}

void clear_screen() {
    printf("\033[H\033[2J");
}

int main() {
    srand(time(NULL));

    int screen[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = rand() % NUM_COLORS;
        }
    }

    while (1) {
        clear_screen();
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                draw_pixel(j, i, colors[screen[i][j]]);
            }
        }
        printf("\n");
        fflush(stdout);
        usleep(100000);
    }

    return 0;
}