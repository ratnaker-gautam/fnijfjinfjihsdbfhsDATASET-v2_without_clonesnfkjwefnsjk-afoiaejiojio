//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define WIDTH 80
#define HEIGHT 25

void print_image(char *image, int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", image[i * width + j]);
        }
        printf("\n");
    }
}

void image_to_ascii(char *image, int width, int height, char *ascii) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int value = (int) image[i * width + j] / 32;
            ascii[i * WIDTH + j] = (value % 6) + '0';
        }
    }
}

int main() {
    char image[HEIGHT * WIDTH];
    char ascii[HEIGHT * WIDTH];

    // Read image data from file
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Could not open image file.\n");
        exit(1);
    }
    fread(image, sizeof(char), HEIGHT * WIDTH, fp);
    fclose(fp);

    // Convert image to ASCII art
    image_to_ascii(image, WIDTH, HEIGHT, ascii);

    // Print ASCII art
    printf("ASCII Art:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", ascii[i * WIDTH + j]);
        }
        printf("\n");
    }

    return 0;
}