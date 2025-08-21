//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

typedef struct {
    int width;
    int height;
    unsigned char pixels[MAX_WIDTH][MAX_HEIGHT];
} PGMImage;

void readPGM(const char *filename, PGMImage *image) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: Cannot open file %s\n", filename);
        exit(1);
    }

    char format[3];
    fscanf(file, "%s", format);
    if (strcmp(format, "P5") != 0) {
        fprintf(stderr, "Error: Unsupported file format %s\n", format);
        fclose(file);
        exit(1);
    }

    fscanf(file, "%d %d", &image->width, &image->height);
    int maxVal;
    fscanf(file, "%d", &maxVal);
    fgetc(file); // Consume the newline character after maxVal

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            image->pixels[x][y] = fgetc(file);
        }
    }

    fclose(file);
}

void generateASCII(const PGMImage *image) {
    const char *asciiChars = "@%#*+=-:. ";
    int charListSize = 10; // The number of different ASCII characters

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int pixelValue = image->pixels[x][y];
            int index = (pixelValue * (charListSize - 1)) / 255; // Scale pixel to index
            putchar(asciiChars[index]);
        }
        putchar('\n');
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image.pgm>\n", argv[0]);
        return 1;
    }

    PGMImage image;
    readPGM(argv[1], &image);
    generateASCII(&image);

    return 0;
}