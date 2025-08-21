//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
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
}

void generate_art() {
    int x, y;

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;

            int color_index = rand() % num_colors;

            int r = (palette[color_index].r * (j - y) + (i - x) * palette[color_index].g) / HEIGHT;
            int g = (palette[color_index].g * (j - y) + (i - x) * palette[color_index].b) / HEIGHT;
            int b = (palette[color_index].b * (j - y) + (i - x) * palette[color_index].r) / HEIGHT;

            printf("\033[38;2;%d;%d;%dm ", r, g, b);
        }
        printf("\n");
    }
}

int main() {
    init_palette();
    generate_art();

    return 0;
}