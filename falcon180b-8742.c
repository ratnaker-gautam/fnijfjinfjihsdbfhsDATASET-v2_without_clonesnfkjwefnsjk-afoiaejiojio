//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color palette[MAX_COLORS];
int num_colors;

void init_palette() {
    srand(time(NULL));

    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }

    num_colors = MAX_COLORS;
}

void print_pixel(int x, int y, Color color) {
    printf("\033[38;2;%d;%d;%dm ", color.r, color.g, color.b);
}

void clear_screen() {
    printf("\033[2J");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            print_pixel(j, i, palette[0]);
        }
    }
}

int main() {
    init_palette();

    int x = 0, y = 0;
    int dx = 1, dy = 0;

    while (1) {
        clear_screen();

        for (int i = 0; i < num_colors; i++) {
            Color color = palette[i];
            print_pixel(x, y, color);
        }

        x += dx;
        y += dy;

        if (x == WIDTH - 1 || x == 0) {
            dx = -dx;
        }

        if (y == HEIGHT - 1 || y == 0) {
            dy = -dy;
        }
    }

    return 0;
}