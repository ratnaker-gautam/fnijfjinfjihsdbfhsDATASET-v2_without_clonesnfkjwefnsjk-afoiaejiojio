//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480
#define PIXEL_SIZE 4
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color palette[MAX_COLORS];
int num_colors;

void init_palette() {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
    num_colors = MAX_COLORS;
}

void generate_image(char *filename) {
    FILE *fp;
    int i, j, k;
    unsigned char pixel;
    Color *color_map;

    fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    color_map = (Color *) malloc(num_colors * sizeof(Color));
    for (i = 0; i < num_colors; i++) {
        color_map[i].r = palette[i].r;
        color_map[i].g = palette[i].g;
        color_map[i].b = palette[i].b;
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            k = rand() % num_colors;
            pixel = (color_map[k].r << 4) | (color_map[k].g << 2) | color_map[k].b;
            fputc(pixel, fp);
        }
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));
    init_palette();
    generate_image("image.bmp");
    return 0;
}