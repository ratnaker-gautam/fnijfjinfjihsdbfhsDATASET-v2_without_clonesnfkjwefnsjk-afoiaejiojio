//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: intelligent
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

void init_color_palette(color_t palette[MAX_COLORS]) {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
}

int main() {
    srand(time(NULL));

    color_t palette[MAX_COLORS];
    init_color_palette(palette);

    int image[HEIGHT][WIDTH];
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            image[y][x] = rand() % MAX_COLORS;
        }
    }

    FILE *fp = fopen("image.ppm", "wb");

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (y = HEIGHT - 1; y >= 0; y--) {
        for (x = 0; x < WIDTH; x++) {
            fprintf(fp, "%d %d %d ", palette[image[y][x]].r, palette[image[y][x]].g, palette[image[y][x]].b);
        }
    }

    fclose(fp);

    return 0;
}