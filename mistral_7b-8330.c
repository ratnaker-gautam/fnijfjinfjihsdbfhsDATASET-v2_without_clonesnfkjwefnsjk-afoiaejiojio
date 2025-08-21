//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 64

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Pixel;

Pixel palette[16];
Pixel image[WIDTH][HEIGHT];

void generatePalette() {
    for (int i = 0; i < 16; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
}

void fillPixel(int x, int y, Pixel color) {
    image[x][y].r = color.r;
    image[x][y].g = color.g;
    image[x][y].b = color.b;
}

void generateImage() {
    srand(time(NULL));

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            int index = rand() % 16;
            fillPixel(x, y, palette[index]);
        }
    }
}

void saveImage(const char* filename) {
    FILE* file = fopen(filename, "wb");

    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        return;
    }

    fwrite("PIXEL\n", 7, 1, file);
    fwrite("WIDTH: 64\n", 11, 1, file);
    fwrite("HEIGHT: 64\n", 10, 1, file);

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            fwrite(&image[x][y].r, 1, 1, file);
            fwrite(&image[x][y].g, 1, 1, file);
            fwrite(&image[x][y].b, 1, 1, file);
        }
    }

    fclose(file);
}

int main() {
    generatePalette();
    generateImage();

    saveImage("output.raw");

    return 0;
}