//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: brave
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
    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
    num_colors = MAX_COLORS;
}

void set_pixel(int x, int y, Color color) {
    int index = (y * WIDTH + x) * 3;
    putchar(color.r);
    putchar(color.g);
    putchar(color.b);
}

int main() {
    init_palette();

    FILE *fp = fopen("image.ppm", "wb");

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Color color = palette[rand() % num_colors];
            set_pixel(x, y, color);
        }
    }

    fclose(fp);

    return 0;
}