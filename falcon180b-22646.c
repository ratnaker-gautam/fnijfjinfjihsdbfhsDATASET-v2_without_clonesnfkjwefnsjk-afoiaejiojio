//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

int main(int argc, char *argv[]) {
    srand(time(NULL));

    int colors[MAX_COLORS];
    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i] = rand() % 256;
    }

    int num_colors = rand() % (MAX_COLORS - 1) + 2;

    Color palette[num_colors];
    for (int i = 0; i < num_colors; i++) {
        palette[i].r = colors[rand() % MAX_COLORS];
        palette[i].g = colors[rand() % MAX_COLORS];
        palette[i].b = colors[rand() % MAX_COLORS];
    }

    int image[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = rand() % num_colors;
            image[y][x] = color_index;
        }
    }

    FILE *fp = fopen("image.ppm", "wb");
    if (fp == NULL) {
        printf("Error: could not create image file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fprintf(fp, "%d %d %d ", palette[image[y][x]].r, palette[image[y][x]].g, palette[image[y][x]].b);
        }
    }

    fclose(fp);

    printf("Image generated successfully.\n");

    return 0;
}