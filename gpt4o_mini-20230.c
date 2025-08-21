//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 800
#define MAX_HEIGHT 800
#define ASCII_CHARS " .:-=+*%@#"

// Structure for storing image data
typedef struct {
    int width;
    int height;
    unsigned char pixel[MAX_HEIGHT][MAX_WIDTH]; // Grayscale pixel data
} PGMImage;

// Function to read PGM image
PGMImage *readPGM(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Unable to open file");
        return NULL;
    }

    PGMImage *image = malloc(sizeof(PGMImage));
    if (!image) {
        fclose(file);
        return NULL;
    }

    char format[3];
    fscanf(file, "%2s", format);
    if (strcmp(format, "P5") != 0) {
        printf("Unsupported PGM format\n");
        fclose(file);
        free(image);
        return NULL;
    }

    fscanf(file, "%d %d", &image->width, &image->height);
    fgetc(file); // Read the newline after the dimensions
    fread(image->pixel, sizeof(unsigned char), image->width * image->height, file);
    fclose(file);

    return image;
}

// Function to map pixel value to ASCII character
char pixelToASCII(int pixelValue) {
    int index = (pixelValue * (strlen(ASCII_CHARS) - 1)) / 255;
    return ASCII_CHARS[index];
}

// Function to convert image to ASCII and print it out
void printASCII(PGMImage *image) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            char asciiChar = pixelToASCII(image->pixel[i][j]);
            putchar(asciiChar);
        }
        putchar('\n');
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image.pgm>\n", argv[0]);
        return EXIT_FAILURE;
    }

    PGMImage *image = readPGM(argv[1]);
    if (!image) {
        return EXIT_FAILURE;
    }

    printASCII(image);
    free(image);

    return EXIT_SUCCESS;
}