//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

int main() {
    srand(time(NULL));

    int screen[HEIGHT][WIDTH];
    memset(screen, 0, sizeof(screen));

    Color colors[MAX_COLORS];
    for (int i = 0; i < MAX_COLORS; ++i) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }

    int num_colors = 0;

    while (num_colors < MAX_COLORS) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (screen[y][x] == 0) {
            screen[y][x] = num_colors;
            ++num_colors;
        }
    }

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int color_index = screen[y][x];
            Color color = colors[color_index];

            printf("\033[38;2;%d;%d;%dm ", color.r, color.g, color.b);
        }
        printf("\n");
    }

    return 0;
}