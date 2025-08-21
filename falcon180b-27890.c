//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 50
#define CHAR_SET "~!@#$%^&*()_+-=[]{}|;:,.<>?/\\"

void print_image(char image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", image[i][j]);
        }
        printf("\n");
    }
}

void image_to_ascii(char image[HEIGHT][WIDTH], char ascii_art[HEIGHT * WIDTH]) {
    int index = 0;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int value = image[i][j] / 32;
            ascii_art[index++] = CHAR_SET[value];
        }
    }
}

int main() {
    char image[HEIGHT][WIDTH] = {{0}};
    char ascii_art[HEIGHT * WIDTH] = {0};

    // Example image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                image[i][j] = 'X';
            } else if (i % 2 == 0 && j % 2 == 0) {
                image[i][j] = '.';
            } else {
                image[i][j] = 'O';
            }
        }
    }

    // Convert image to ASCII art
    image_to_ascii(image, ascii_art);

    // Print ASCII art
    printf("ASCII Art:\n");
    for (int i = 0; i < HEIGHT * WIDTH; i++) {
        printf("%c", ascii_art[i]);
    }

    return 0;
}