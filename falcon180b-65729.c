//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 20
#define CHAR_SET ".:-=+*#@"

void print_image(char image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", image[i][j]);
        }
        printf("\n");
    }
}

void convert_to_ascii(char image[HEIGHT][WIDTH], char ascii[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            ascii[i][j] = CHAR_SET[image[i][j] / 32];
        }
    }
}

int main() {
    char image[HEIGHT][WIDTH];
    char ascii[HEIGHT][WIDTH];

    // Initialize image with random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 96 + 32;
        }
    }

    // Convert image to ASCII
    convert_to_ascii(image, ascii);

    // Print ASCII art
    printf("ASCII Art:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", ascii[i][j]);
        }
        printf("\n");
    }

    return 0;
}