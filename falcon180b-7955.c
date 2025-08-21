//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: inquisitive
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

    num_colors = 0;

    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;

        if (palette[i].r == palette[i].g && palette[i].g == palette[i].b) {
            num_colors++;
        }
    }
}

void draw_pixel(int x, int y, Color color) {
    printf("%c%c%c", color.r, color.g, color.b);
}

int main() {
    init_palette();

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int index = rand() % num_colors;
            Color color = palette[index];

            draw_pixel(j, i, color);
        }
    }

    return 0;
}