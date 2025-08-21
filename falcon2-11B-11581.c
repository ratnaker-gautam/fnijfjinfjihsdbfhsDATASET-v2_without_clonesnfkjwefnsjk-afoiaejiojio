//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 20
#define HEIGHT 20
#define MAX_COLOR 256

typedef struct {
    int r, g, b;
} color;

typedef struct {
    color colors[MAX_COLOR];
} palette;

typedef struct {
    int width, height;
    palette palette;
} image;

void generate_palette(image *image) {
    srand(time(NULL));
    for (int i = 0; i < MAX_COLOR; i++) {
        image->palette.colors[i].r = rand() % MAX_COLOR;
        image->palette.colors[i].g = rand() % MAX_COLOR;
        image->palette.colors[i].b = rand() % MAX_COLOR;
    }
}

void generate_image(image *image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int index = y * image->width + x;
            image->palette.colors[index].r = rand() % MAX_COLOR;
            image->palette.colors[index].g = rand() % MAX_COLOR;
            image->palette.colors[index].b = rand() % MAX_COLOR;
        }
    }
}

int main() {
    image image;
    generate_palette(&image);
    generate_image(&image);
    printf("Generated image:\n");
    for (int y = 0; y < image.height; y++) {
        for (int x = 0; x < image.width; x++) {
            int index = y * image.width + x;
            printf("(%d,%d) ", x, y);
            printf("(%d,%d,%d)\n", image.palette.colors[index].r, image.palette.colors[index].g, image.palette.colors[index].b);
        }
    }
    return 0;
}