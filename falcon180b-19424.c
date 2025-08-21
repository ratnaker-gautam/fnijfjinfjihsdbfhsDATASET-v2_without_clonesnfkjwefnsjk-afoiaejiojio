//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: puzzling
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
    srand(time(0));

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

        printf("%d %d %d\n", r, g, b);
    }
}

int main() {
    init_palette();

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = rand() % num_colors;
            set_pixel(x, y, color_index);
        }
    }

    return 0;
}