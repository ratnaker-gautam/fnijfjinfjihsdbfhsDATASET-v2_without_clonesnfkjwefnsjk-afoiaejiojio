//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    unsigned char r, g, b;
} RGB;

typedef struct {
    unsigned char intensity;
} Grayscale;

RGB image[HEIGHT][WIDTH];
Grayscale grayscale[HEIGHT][WIDTH];

void readImage(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    fread(image, sizeof(RGB), HEIGHT * WIDTH, fp);
    fclose(fp);
}

void convertGrayscale() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grayscale[i][j].intensity = (image[i][j].r + image[i][j].g + image[i][j].b) / 3;
        }
    }
}

void printAsciiArt() {
    char characters[] = ".,-;:+=*#%@";
    int numCharacters = strlen(characters);
    double scalingFactor = (double)numCharacters / 255;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int index = (int)(grayscale[i][j].intensity * scalingFactor);
            printf("%c", characters[index]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <image file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    readImage(argv[1]);
    convertGrayscale();
    printAsciiArt();

    return EXIT_SUCCESS;
}