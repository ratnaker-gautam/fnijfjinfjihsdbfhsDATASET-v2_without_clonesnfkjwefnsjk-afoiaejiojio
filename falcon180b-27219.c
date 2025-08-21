//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: surrealist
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

void set_pixel(int x, int y, Color color) {
    printf("%d,%d:%d,%d,%d\n", x, y, color.r, color.g, color.b);
}

int main() {
    init_palette();

    int x = 0;
    int y = 0;
    int dx = 1;
    int dy = 0;

    while (1) {
        set_pixel(x, y, palette[0]);

        if (x == WIDTH - 1 || y == HEIGHT - 1) {
            dx = -dx;
            dy = -dy;
        }

        x += dx;
        y += dy;
    }

    return 0;
}