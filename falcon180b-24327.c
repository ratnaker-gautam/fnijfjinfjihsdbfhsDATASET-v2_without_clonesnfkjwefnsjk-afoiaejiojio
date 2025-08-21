//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: optimized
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

void init_palette() {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
}

void draw_pixel(int x, int y, Color color) {
    int index = (y * WIDTH + x) * 3;
    putchar(color.r);
    putchar(color.g);
    putchar(color.b);
}

int main() {
    srand(time(NULL));
    init_palette();

    FILE *fp = fopen("output.ppm", "wb");

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            Color color = palette[rand() % MAX_COLORS];
            draw_pixel(x, y, color);
        }
    }

    fclose(fp);

    return 0;
}