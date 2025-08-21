//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: complex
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
    num_colors = MAX_COLORS;
}

int get_color_index(int r, int g, int b) {
    int min_dist = 1000000;
    int min_index = -1;

    for (int i = 0; i < num_colors; i++) {
        int dist = (palette[i].r - r) * (palette[i].r - r) +
            (palette[i].g - g) * (palette[i].g - g) +
            (palette[i].b - b) * (palette[i].b - b);

        if (dist < min_dist) {
            min_dist = dist;
            min_index = i;
        }
    }

    return min_index;
}

void draw_pixel(int x, int y, int color_index) {
    printf("%c%c%c", 27, 91 + (color_index % 8), 48 + (color_index / 8));
    printf("%c%cH", 27, y + 1);
    printf("%c%c%c%c", 27, 91 + (color_index % 8), 48 + (color_index / 8), 27, x + 1);
}

int main() {
    init_palette();

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = get_color_index(x, y, x + y);
            draw_pixel(x, y, color_index);
        }
    }

    return 0;
}