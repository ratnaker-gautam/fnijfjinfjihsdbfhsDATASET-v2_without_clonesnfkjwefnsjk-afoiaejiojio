//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: irregular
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

void set_pixel(int x, int y, int color_index) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        int r = palette[color_index].r;
        int g = palette[color_index].g;
        int b = palette[color_index].b;
        printf("%c%c%c", r, g, b);
    }
}

int main() {
    init_palette();

    int x = 0;
    int y = 0;
    int dx = 1;
    int dy = 1;

    while (1) {
        system("clear");
        for (int i = 0; i < num_colors; i++) {
            set_pixel(x, y, i);
            x++;
        }
        x = 0;
        y++;

        if (y >= HEIGHT) {
            dy = -1;
            x = 0;
        }

        if (x >= WIDTH) {
            dx = -1;
            y = 0;
        }

        if (y <= 0) {
            dy = 1;
        }

        if (x <= 0) {
            dx = 1;
        }

        usleep(100000);
    }

    return 0;
}