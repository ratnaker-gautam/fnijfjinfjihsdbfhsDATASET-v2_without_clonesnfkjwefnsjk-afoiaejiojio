//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 50
#define MAX_COLORS 256

typedef struct {
    int r, g, b;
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

void draw_pixel(int x, int y, Color color) {
    printf("\033[38;2;%d;%d;%dm ", color.r, color.g, color.b);
}

void clear_screen() {
    printf("\033[H\033[2J");
}

int main() {
    init_palette();

    int x = 0, y = 0;
    int dx = 1, dy = 0;

    while (1) {
        clear_screen();

        for (int i = 0; i < num_colors; i++) {
            draw_pixel(x, y, palette[i]);
        }

        x += dx;
        y += dy;

        if (x == WIDTH || x == 0 || y == HEIGHT || y == 0) {
            dx = -dx;
            dy = -dy;
        }

        usleep(10000);
    }

    return 0;
}