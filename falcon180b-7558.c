//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLORS 256

// Pixel structure
typedef struct {
    int x, y;
    int r, g, b;
} Pixel;

// Generate a random color
void generateColor(int* r, int* g, int* b) {
    *r = rand() % 256;
    *g = rand() % 256;
    *b = rand() % 256;
}

// Draw a pixel
void drawPixel(Pixel* img, int x, int y, int r, int g, int b) {
    int index = y * WIDTH + x;
    img[index].r = r;
    img[index].g = g;
    img[index].b = b;
}

// Generate a random shape
void generateShape(Pixel* img, int x, int y, int size) {
    int r, g, b;
    generateColor(&r, &g, &b);
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            drawPixel(img, x + i, y + j, r, g, b);
        }
    }
}

// Generate a random image
void generateImage(Pixel* img) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int r, g, b;
            generateColor(&r, &g, &b);
            drawPixel(img, j, i, r, g, b);
        }
    }
}

// Save the image to a file
void saveImage(Pixel* img, char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error: Could not save image to file.\n");
        exit(1);
    }
    fwrite(img, sizeof(Pixel), WIDTH * HEIGHT, file);
    fclose(file);
}

int main() {
    Pixel* img = malloc(WIDTH * HEIGHT * sizeof(Pixel));
    if (img == NULL) {
        printf("Error: Could not allocate memory for image.\n");
        exit(1);
    }

    generateImage(img);
    saveImage(img, "image.png");

    free(img);
    return 0;
}