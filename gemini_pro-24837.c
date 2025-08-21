//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define IMAGE_WIDTH 640
#define IMAGE_HEIGHT 480

unsigned char image[IMAGE_WIDTH * IMAGE_HEIGHT];

void readImage(char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        exit(1);
    }
    fread(image, 1, IMAGE_WIDTH * IMAGE_HEIGHT, file);
    fclose(file);
}

void writeImage(char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        exit(1);
    }
    fwrite(image, 1, IMAGE_WIDTH * IMAGE_HEIGHT, file);
    fclose(file);
}

void convertImageToAscii() {
    for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
        int brightness = image[i];
        char character = " ";
        if (brightness < 32) {
            character = "%";
        } else if (brightness < 64) {
            character = "#";
        } else if (brightness < 128) {
            character = "+";
        } else if (brightness < 192) {
            character = "*";
        } else {
            character = " ";
        }
        printf("%c", character);
        if ((i + 1) % IMAGE_WIDTH == 0) {
            printf("\n");
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input image file> <output text file>\n", argv[0]);
        exit(1);
    }

    readImage(argv[1]);
    convertImageToAscii();
    writeImage(argv[2]);

    return 0;
}