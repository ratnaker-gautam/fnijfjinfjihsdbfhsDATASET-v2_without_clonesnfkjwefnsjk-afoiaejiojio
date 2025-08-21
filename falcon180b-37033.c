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

void draw_pixel(int x, int y, Color color) {
    printf("%c%c%c", color.r, color.g, color.b);
}

void surrealist_art() {
    init_palette();

    int x = 0;
    int y = 0;

    while (y < HEIGHT) {
        while (x < WIDTH) {
            int color_index = rand() % num_colors;
            Color color = palette[color_index];

            draw_pixel(x, y, color);

            x++;
        }
        y++;
        x = 0;
    }
}

int main() {
    surrealist_art();

    return 0;
}