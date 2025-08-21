//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256
#define MAX_PIXELS WIDTH * HEIGHT

// Function prototypes
void initColors(int colors[]);
void generateImage(int pixels[]);
void savePPM(const char* filename, int* data, int width, int height);

int main(int argc, char** argv) {
    srand(time(NULL));

    int colors[MAX_COLORS];
    initColors(colors);

    int pixels[MAX_PIXELS];
    generateImage(pixels);

    char filename[20];
    sprintf(filename, "image_%d.ppm", rand() % 1000);
    savePPM(filename, pixels, WIDTH, HEIGHT);

    printf("Image saved as %s\n", filename);
    return 0;
}

void initColors(int colors[]) {
    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i] = rand() % 256;
    }
}

void generateImage(int pixels[]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int index = y * WIDTH + x;
            pixels[index] = rand() % MAX_COLORS;
        }
    }
}

void savePPM(const char* filename, int* data, int width, int height) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", width, height, 255);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int value = data[y * width + x];
            fprintf(fp, "%d ", value);
        }
    }

    fclose(fp);
}