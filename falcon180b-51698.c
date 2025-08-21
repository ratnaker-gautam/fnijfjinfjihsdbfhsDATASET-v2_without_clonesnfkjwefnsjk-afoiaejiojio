//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_INT 1000000
#define BIT_DEPTH 8

typedef struct {
    int x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

Color pixel_value(int x, int y) {
    Color color;
    color.r = rand() % MAX_INT;
    color.g = rand() % MAX_INT;
    color.b = rand() % MAX_INT;
    return color;
}

void apply_watermark(Color *image) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (x % 10 == 0 && y % 10 == 0) {
                image[y * WIDTH + x].r = 0;
                image[y * WIDTH + x].g = 0;
                image[y * WIDTH + x].b = 0;
            }
        }
    }
}

void save_image(Color *image, char *filename) {
    FILE *fp;
    fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", filename);
        exit(1);
    }
    fwrite(image, sizeof(Color), WIDTH * HEIGHT, fp);
    fclose(fp);
}

int main() {
    srand(time(NULL));
    Color *image = malloc(WIDTH * HEIGHT * sizeof(Color));
    if (image == NULL) {
        printf("Error: Could not allocate memory.\n");
        exit(1);
    }
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y * WIDTH + x] = pixel_value(x, y);
        }
    }
    apply_watermark(image);
    char filename[20];
    sprintf(filename, "image_%d.bmp", rand() % MAX_INT);
    save_image(image, filename);
    free(image);
    return 0;
}