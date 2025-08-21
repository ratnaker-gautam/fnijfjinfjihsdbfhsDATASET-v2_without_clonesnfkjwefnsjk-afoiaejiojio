//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: dynamic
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
} color_t;

void init_colors(color_t colors[MAX_COLORS]) {
    int i;
    for (i = 0; i < MAX_COLORS; ++i) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
}

void draw_pixel(int x, int y, color_t color, FILE *fp) {
    fprintf(fp, "setpixel(%d,%d,\"%02X%02X%02X\");\n", x, y, color.r, color.g, color.b);
}

int main() {
    srand(time(NULL));

    color_t colors[MAX_COLORS];
    init_colors(colors);

    FILE *fp = fopen("pixel_art.txt", "w");

    fprintf(fp, "size(%d,%d);\n", WIDTH, HEIGHT);
    fprintf(fp, "background(\"white\");\n");

    int num_pixels = WIDTH * HEIGHT;
    int pixel_index = 0;

    while (pixel_index < num_pixels) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (pixel_index % 50 == 0) {
            fprintf(fp, "comment(\"Pixel %d\");\n", pixel_index);
        }

        draw_pixel(x, y, colors[pixel_index % MAX_COLORS], fp);
        ++pixel_index;
    }

    fclose(fp);

    return 0;
}