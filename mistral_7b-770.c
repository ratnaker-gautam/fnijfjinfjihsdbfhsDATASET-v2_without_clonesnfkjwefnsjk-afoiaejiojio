//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 30
#define HEIGHT 15
#define MAX_CHAR 94

void image_to_ascii(int image[HEIGHT][WIDTH]) {
    int i, j, symbol_index = 0;
    char ascii_art[HEIGHT][WIDTH * 3];

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (image[i][j] > 127) { // if pixel value is greater than ASCII value of '.'
                image[i][j] -= 128; // subtract 128 to get negative value
                ascii_art[i][j * 3] = ' ';
                ascii_art[i][j * 3 + 1] = ' ';
                ascii_art[i][j * 3 + 2] = ' ';

                if (image[i][j] < -45) { // if negative value is less than -45, use '^' symbol
                    ascii_art[i][j * 3] = '^';
                    symbol_index = -image[i][j] / 8;
                    ascii_art[i][j * 3 + 1] = "//////"[symbol_index];
                    ascii_art[i][j * 3 + 2] = "//////"[symbol_index + 6];
                } else { // else use 'o' symbol
                    ascii_art[i][j * 3] = 'o';
                    symbol_index = abs(image[i][j]) / 8;
                    ascii_art[i][j * 3 + 1] = "......"[symbol_index];
                    ascii_art[i][j * 3 + 2] = "......"[symbol_index + 6];
                }
            } else { // if pixel value is less than or equal to ASCII value of '.'
                ascii_art[i][j * 3] = '.';
                ascii_art[i][j * 3 + 1] = '.';
                ascii_art[i][j * 3 + 2] = '.';
            }
        }
        ascii_art[i][WIDTH * 3] = '\n';
    }

    printf("Generated ASCII art:\n");
    for (i = 0; i < HEIGHT; i++) {
        printf("%s", ascii_art[i]);
    }
}

void generate_random_image(int image[HEIGHT][WIDTH]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH];

    srand(time(NULL));
    generate_random_image(image);
    image_to_ascii(image);

    return 0;
}