//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 30
#define HEIGHT 10

void convert_image_to_ascii(unsigned char image[HEIGHT][WIDTH]) {
    char ascii_art[HEIGHT][WIDTH * 3];
    int i, j, index;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            index = i * WIDTH + j;

            switch (image[i][j]) {
                case 0:
                    strncpy(ascii_art[i] + index * 3, "  __  ", 6);
                    break;
                case 255:
                    strncpy(ascii_art[i] + index * 3, "|_||_|", 6);
                    break;
                default:
                    index = image[i][j];
                    ascii_art[i][index * 3] = '|';
                    ascii_art[i][index * 3 + 1] = (index > 128) ? '.' : '*';
                    ascii_art[i][index * 3 + 2] = (index > 128) ? ' ' : '_';
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        printf("\n");
        for (j = 0; j < WIDTH; j++) {
            printf("%s", ascii_art[i] + j * 3);
        }
    }
}

int main() {
    unsigned char image[HEIGHT][WIDTH];
    int i, j;

    // Initialize image with some random values
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    printf("Original Image:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    printf("\nASCII Art:\n");
    convert_image_to_ascii(image);

    return 0;
}