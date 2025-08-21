//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Donald Knuth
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

void set_pixel(int x, int y, Color color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        printf("\033[38;2;%d;%d;%dm ", color.r, color.g, color.b);
    }
}

void clear_screen() {
    printf("\033[H\033[2J");
}

int main() {
    init_palette();

    int x = 0;
    int y = 0;
    int dx = 1;
    int dy = 0;

    while (1) {
        clear_screen();

        for (int i = 0; i < num_colors; i++) {
            set_pixel(x, y, palette[i]);
            x++;
        }

        x = 0;
        y++;

        if (y >= HEIGHT) {
            y = 0;
            dx = -1;
            dy = 0;
        } else if (x >= WIDTH) {
            x = 0;
            dx = 1;
            dy = 0;
        } else if (x <= 0) {
            x = WIDTH - 1;
            dx = -1;
            dy = 0;
        } else if (y <= 0) {
            y = HEIGHT - 1;
            dx = 1;
            dy = 0;
        }
    }

    return 0;
}