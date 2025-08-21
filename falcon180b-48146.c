//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define PIXEL_SIZE 5
#define NUM_COLORS 8

enum {
    RED = 0,
    ORANGE,
    YELLOW,
    GREEN,
    BLUE,
    INDIGO,
    VIOLET,
    BLACK
};

int main() {
    srand(time(NULL));

    int screen[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = rand() % NUM_COLORS;
        }
    }

    int start_x = rand() % WIDTH;
    int start_y = rand() % HEIGHT;
    int end_x = rand() % WIDTH;
    int end_y = rand() % HEIGHT;

    for (int i = 0; i < 100; i++) {
        int color = screen[start_y][start_x];
        for (int j = 0; j < i; j++) {
            int new_x = start_x + (end_x - start_x) * j / 100;
            int new_y = start_y + (end_y - start_y) * j / 100;
            screen[new_y][new_x] = color;
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("#%06X", screen[y][x]);
        }
        printf("\n");
    }

    return 0;
}