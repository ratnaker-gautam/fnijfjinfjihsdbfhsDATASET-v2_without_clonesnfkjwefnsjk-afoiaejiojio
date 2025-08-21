//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

typedef unsigned char byte;

byte image[WIDTH * HEIGHT];

void loadImage(char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(1);
    }
    fread(image, WIDTH * HEIGHT, 1, file);
    fclose(file);
}

void printAsciiArt() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            byte pixel = image[i * WIDTH + j];
            if (pixel < 32) {
                printf(" ");
            } else if (pixel < 64) {
                printf(".");
            } else if (pixel < 96) {
                printf(",");
            } else if (pixel < 128) {
                printf(":");
            } else if (pixel < 160) {
                printf(";");
            } else if (pixel < 192) {
                printf("!");
            } else if (pixel < 224) {
                printf("#");
            } else {
                printf("@");
            }
        }
        printf("\n");
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    loadImage(argv[1]);
    printAsciiArt();
    return 0;
}