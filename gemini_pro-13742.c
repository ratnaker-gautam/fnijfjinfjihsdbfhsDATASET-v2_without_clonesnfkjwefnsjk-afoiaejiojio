//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// Image dimensions
#define WIDTH 512
#define HEIGHT 512

// Pixel structure
typedef struct {
    unsigned char r, g, b;
} pixel;

// Image data
pixel image[WIDTH][HEIGHT];

// Function to read an image from a file
void read_image(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Read the image header
    unsigned char header[54];
    fread(header, sizeof(header), 1, fp);

    // Read the image data
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            fread(&image[i][j], sizeof(pixel), 1, fp);
        }
    }

    fclose(fp);
}

// Function to write an image to a file
void write_image(char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Write the image header
    unsigned char header[54];
    fread(header, sizeof(header), 1, fp);

    // Write the image data
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            fwrite(&image[i][j], sizeof(pixel), 1, fp);
        }
    }

    fclose(fp);
}

// Function to flip an image vertically
void flip_vertical() {
    for (int i = 0; i < HEIGHT / 2; i++) {
        for (int j = 0; j < WIDTH; j++) {
            pixel temp = image[i][j];
            image[i][j] = image[HEIGHT - i - 1][j];
            image[HEIGHT - i - 1][j] = temp;
        }
    }
}

// Function to flip an image horizontally
void flip_horizontal() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            pixel temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }
}

// Function to change the brightness of an image
void change_brightness(int value) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j].r = image[i][j].r + value;
            image[i][j].g = image[i][j].g + value;
            image[i][j].b = image[i][j].b + value;
        }
    }
}

// Function to change the contrast of an image
void change_contrast(int value) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j].r = image[i][j].r * value;
            image[i][j].g = image[i][j].g * value;
            image[i][j].b = image[i][j].b * value;
        }
    }
}

// Main function
int main() {
    // Read the image from a file
    read_image("image.bmp");

    // Flip the image vertically
    flip_vertical();

    // Change the brightness of the image
    change_brightness(50);

    // Change the contrast of the image
    change_contrast(1.5);

    // Write the image to a file
    write_image("new_image.bmp");

    return 0;
}