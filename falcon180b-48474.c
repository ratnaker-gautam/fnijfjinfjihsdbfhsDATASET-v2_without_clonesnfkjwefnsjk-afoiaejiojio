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
} color_t;

void init_colors(color_t colors[MAX_COLORS]) {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
}

void draw_pixel(int x, int y, color_t color, FILE *fp) {
    fprintf(fp, "%.3d,%.3d,%.3d\n", color.r, color.g, color.b);
}

int main() {
    srand(time(NULL));

    color_t colors[MAX_COLORS];
    init_colors(colors);

    FILE *fp = fopen("pixels.txt", "w");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            color_t c = colors[rand() % MAX_COLORS];
            draw_pixel(x, y, c, fp);
        }
    }

    fclose(fp);

    printf("Done.\n");
    return 0;
}