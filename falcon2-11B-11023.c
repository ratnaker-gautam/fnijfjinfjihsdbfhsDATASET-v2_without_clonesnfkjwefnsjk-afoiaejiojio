//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 40
#define MAX_COLOR 256

typedef struct {
    int width;
    int height;
    int color[MAX_WIDTH][MAX_HEIGHT];
} Image;

void drawPixel(Image *image, int x, int y, int color) {
    if (x < 0 || y < 0 || x >= image->width || y >= image->height) {
        return;
    }
    image->color[x][y] = color;
}

void drawSmiley(Image *image) {
    drawPixel(image, 0, 0, 255);  // Set top-left pixel to white
    drawPixel(image, 0, 1, 255);  // Set top-right pixel to white
    drawPixel(image, 1, 1, 0);    // Set bottom-right pixel to black
    drawPixel(image, 1, 0, 0);    // Set bottom-left pixel to black
}

void saveImage(Image *image, char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        exit(1);
    }

    int i, j;
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            fprintf(file, "%d,%d,%d\n", j, i, image->color[j][i]);
        }
    }

    fclose(file);
}

int main() {
    Image image;
    image.width = MAX_WIDTH;
    image.height = MAX_HEIGHT;
    image.color[0][0] = 255;
    image.color[0][1] = 255;
    image.color[1][1] = 0;
    image.color[1][0] = 0;

    drawSmiley(&image);
    saveImage(&image, "smiley.txt");

    return 0;
}