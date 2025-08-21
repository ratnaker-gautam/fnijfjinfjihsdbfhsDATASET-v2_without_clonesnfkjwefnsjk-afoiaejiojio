//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 5
#define HEIGHT 5

void image_to_ascii(unsigned char *image) {
    static char ascii_art[WIDTH * 2 + 1][HEIGHT * 2 + 2];
    int x, y, idx;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            idx = y * WIDTH + x;
            if (image[idx] == 0) {
                ascii_art[y][x * 2] = ' ';
                ascii_art[y][x * 2 + 1] = ' ';
                ascii_art[y + 1][x * 2] = ' ';
                ascii_art[y + 1][x * 2 + 1] = ' ';
            } else {
                ascii_art[y][x * 2] = 'O';
                ascii_art[y][x * 2 + 1] = 'O';
                ascii_art[y + 1][x * 2] = '|';
                ascii_art[y + 1][x * 2 + 1] = '|';
            }
        }
    }

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%s\n", ascii_art[y] + x * 2);
        }
        printf("\n");
    }
}

int main(void) {
    unsigned char image[WIDTH * HEIGHT];
    int x, y;

    memset(image, 0, WIDTH * HEIGHT);

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            image[(y * WIDTH) + x] = (x + y) % 2;
        }
    }

    image_to_ascii(image);

    return 0;
}