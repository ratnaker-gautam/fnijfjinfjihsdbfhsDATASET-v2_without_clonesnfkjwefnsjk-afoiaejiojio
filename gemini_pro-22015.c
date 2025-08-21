//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Image dimensions
#define WIDTH 320
#define HEIGHT 240

// Image data type
typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} pixel;

// Image buffer
pixel image[WIDTH][HEIGHT];

// Flip the image vertically
void flip_vertical() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT / 2; j++) {
            pixel temp = image[i][j];
            image[i][j] = image[i][HEIGHT - 1 - j];
            image[i][HEIGHT - 1 - j] = temp;
        }
    }
}

// Flip the image horizontally
void flip_horizontal() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            pixel temp = image[j][i];
            image[j][i] = image[WIDTH - 1 - j][i];
            image[WIDTH - 1 - j][i] = temp;
        }
    }
}

// Change the brightness of the image
void change_brightness(int brightness) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j].r = (image[i][j].r + brightness) & 0xFF;
            image[i][j].g = (image[i][j].g + brightness) & 0xFF;
            image[i][j].b = (image[i][j].b + brightness) & 0xFF;
        }
    }
}

// Change the contrast of the image
void change_contrast(int contrast) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j].r = (image[i][j].r * contrast) / 100;
            image[i][j].g = (image[i][j].g * contrast) / 100;
            image[i][j].b = (image[i][j].b * contrast) / 100;
        }
    }
}

// Load an image from a file
void load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    fread(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

// Save an image to a file
void save_image(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    fwrite(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

// Print the image to the console
void print_image() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%02X%02X%02X ", image[i][j].r, image[i][j].g, image[i][j].b);
        }
        printf("\n");
    }
}

int main() {
    // Load the image from a file
    load_image("image.bmp");

    // Flip the image vertically
    flip_vertical();

    // Flip the image horizontally
    flip_horizontal();

    // Change the brightness of the image
    change_brightness(50);

    // Change the contrast of the image
    change_contrast(150);

    // Save the image to a file
    save_image("processed_image.bmp");

    // Print the image to the console
    print_image();

    return 0;
}