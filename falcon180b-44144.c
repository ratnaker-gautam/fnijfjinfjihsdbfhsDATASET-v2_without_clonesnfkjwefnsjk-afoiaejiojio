//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

typedef struct {
    int r, g, b;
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

void generate_image(char* filename, int width, int height, Color* colors, int num_colors) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", width, height);

    int x, y;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            int index = rand() % num_colors;
            fprintf(fp, "%d %d %d ", colors[index].r, colors[index].g, colors[index].b);
        }
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));
    init_palette();

    char filename[100];
    sprintf(filename, "image_%d.png", num_colors);

    generate_image(filename, WIDTH, HEIGHT, palette, num_colors);

    printf("Generated image: %s\n", filename);

    return 0;
}