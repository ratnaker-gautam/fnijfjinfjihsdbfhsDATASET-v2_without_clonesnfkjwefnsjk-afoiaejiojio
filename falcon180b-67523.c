//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50
#define MAX_COLORS 8

typedef struct {
    int r, g, b;
} Color;

Color colors[MAX_COLORS] = {
    {255, 0, 0}, // Red
    {0, 255, 0}, // Green
    {0, 0, 255}, // Blue
    {255, 255, 0}, // Yellow
    {255, 0, 255}, // Magenta
    {0, 255, 255}, // Cyan
    {255, 128, 0}, // Orange
    {128, 0, 255}  // Purple
};

void generate_pixel_art(int width, int height, Color *colors, char *filename) {
    FILE *fp;
    int i, j, color_index;

    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            color_index = rand() % MAX_COLORS;
            fprintf(fp, "%c", (colors[color_index].r << 5) | (colors[color_index].g << 2) | colors[color_index].b);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));

    generate_pixel_art(WIDTH, HEIGHT, colors, "pixel_art.txt");

    printf("Pixel art generated and saved to 'pixel_art.txt'\n");

    return 0;
}