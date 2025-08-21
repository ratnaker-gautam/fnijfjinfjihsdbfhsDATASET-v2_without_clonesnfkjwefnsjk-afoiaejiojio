//Falcon2-11B DATASET v1.0 Category: Image to ASCII art converter ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct pixel {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
};

typedef struct pixel pixel;

struct ascii {
    char *ascii;
    int width;
    int height;
};

typedef struct ascii ascii;

void convertImage(pixel *image, ascii *ascii) {
    for (int y = 0; y < ascii->height; y++) {
        for (int x = 0; x < ascii->width; x++) {
            char color[3];
            sprintf(color, "%2X%2X%2X", image[y*ascii->width + x].red, image[y*ascii->width + x].green, image[y*ascii->width + x].blue);
            ascii->ascii[y*ascii->width + x] = color[0];
        }
    }
}

void printAscii(ascii *ascii) {
    for (int y = 0; y < ascii->height; y++) {
        for (int x = 0; x < ascii->width; x++) {
            printf("%c", ascii->ascii[y*ascii->width + x]);
        }
        printf("\n");
    }
}

int main() {
    pixel image[100][100];
    ascii ascii;

    ascii.width = 100;
    ascii.height = 100;
    ascii.ascii = (char *)malloc(ascii.width * ascii.height * sizeof(char));

    for (int y = 0; y < ascii.height; y++) {
        for (int x = 0; x < ascii.width; x++) {
            image[y][x].red = 255;
            image[y][x].green = 0;
            image[y][x].blue = 0;
        }
    }

    convertImage(image, &ascii);
    printAscii(&ascii);

    return 0;
}