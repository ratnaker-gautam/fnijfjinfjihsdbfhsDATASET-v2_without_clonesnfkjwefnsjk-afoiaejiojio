//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: single-threaded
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
int num_colors = 0;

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
    printf("#%02x%02x%02x\n", color.r, color.g, color.b);
}

int main() {
    init_palette();

    int x = 0;
    int y = 0;
    int dx = 1;
    int dy = 1;

    while (1) {
        for (int i = 0; i < num_colors; i++) {
            Color color = palette[i];
            set_pixel(x, y, color);
            x++;
        }
        y++;

        if (x == WIDTH || y == HEIGHT) {
            break;
        }

        if (dx == 1) {
            dy = 1;
        } else if (dy == 1) {
            dx = 1;
        } else if (dx == -1) {
            dy = -1;
        } else if (dy == -1) {
            dx = -1;
        }
    }

    return 0;
}