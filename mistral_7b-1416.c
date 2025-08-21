//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 32
#define HEIGHT 32
#define MAX_INTENSITY 255
#define ASCII_CHARS_LEN 128
#define ASCII_CHARS_MIN_INTENSITY 0
#define ASCII_CHARS_COUNT (MAX_INTENSITY - ASCII_CHARS_MIN_INTENSITY + 1)

char ascii_chars[ASCII_CHARS_LEN] = {
    ' ', '.', ':', '+', '=', '-', '|', '*', 'O', 'o', 'X', 'x', '>', '<', '?',
    '@', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N',
    'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'Z', '[', ']', '{', '}', '`', 'a', 'b',
    'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'p', 'q', 'r', 's',
    't', 'u', 'v', 'w', 'z', '\\', '^', '_', '`', 'b', 'd', 'f', 'g', 'j', 'n', 'p',
    'q', 'w', 'z'
};

int image[WIDTH][HEIGHT];

void convert_image_to_ascii_art(void) {
    char ascii_art[WIDTH * HEIGHT + (WIDTH * HEIGHT) / 2];
    int x, y, intensity;

    memset(ascii_art, 0, WIDTH * HEIGHT + (WIDTH * HEIGHT) / 2);

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            intensity = image[x][y];
            if (intensity > MAX_INTENSITY || intensity < 0) {
                printf("Error: Intensity value out of range!\n");
                exit(EXIT_FAILURE);
            }

            ascii_art[y * WIDTH + x] = ascii_chars[intensity / (ASCII_CHARS_COUNT / 2)];
            if (x < WIDTH - 1) {
                ascii_art[y * WIDTH + x + 1] = ascii_chars[intensity % (ASCII_CHARS_COUNT / 2)];
            }
        }
    }

    puts("ASCII Art:");
    printf("%s\n", ascii_art);
}

int main(void) {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            image[x][y] = rand() % MAX_INTENSITY;
        }
    }

    convert_image_to_ascii_art();

    return EXIT_SUCCESS;
}