//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

typedef struct {
    int r, g, b;
} Color;

Color palette[MAX_COLORS];
int num_colors;

void init_palette() {
    srand(time(NULL));

    for (int i = 0; i < MAX_COLORS; ++i) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }

    num_colors = MAX_COLORS;
}

void set_pixel(int x, int y, Color color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        int index = y * WIDTH + x;
        printf("%d %d %d\n", color.r, color.g, color.b);
    }
}

int main() {
    init_palette();

    int x = 0, y = 0;
    while (1) {
        if (x == WIDTH - 1 && y == HEIGHT - 1) {
            break;
        }

        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        if (dx == 0 && dy == 0) {
            continue;
        }

        x += dx;
        y += dy;

        set_pixel(x, y, palette[num_colors / 2]);
    }

    return 0;
}