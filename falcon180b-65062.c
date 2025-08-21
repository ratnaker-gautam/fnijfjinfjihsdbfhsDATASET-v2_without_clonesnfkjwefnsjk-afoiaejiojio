//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

void init_color_palette(Color palette[MAX_COLORS]) {
    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
}

void generate_pixel_art(int width, int height, Color palette[MAX_COLORS], char output_file[100]) {
    FILE *fp = fopen(output_file, "wb");

    if (fp == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", width, height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = rand() % MAX_COLORS;
            fprintf(fp, "%d %d %d ", palette[index].r, palette[index].g, palette[index].b);
        }
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));

    Color palette[MAX_COLORS];
    init_color_palette(palette);

    char output_file[100] = "pixel_art.png";
    generate_pixel_art(WIDTH, HEIGHT, palette, output_file);

    printf("Pixel art generated and saved to %s.\n", output_file);

    return 0;
}