//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

// Image properties
#define WIDTH 512
#define HEIGHT 512
#define CHANNELS 3 // RGB

// Image data
unsigned char image[HEIGHT][WIDTH][CHANNELS];

// Function to flip the image vertically
void flip_vertical() {
    for (int i = 0; i < HEIGHT / 2; i++) {
        for (int j = 0; j < WIDTH; j++) {
            for (int k = 0; k < CHANNELS; k++) {
                // Swap the pixels at (i, j) and (HEIGHT - 1 - i, j)
                unsigned char temp = image[i][j][k];
                image[i][j][k] = image[HEIGHT - 1 - i][j][k];
                image[HEIGHT - 1 - i][j][k] = temp;
            }
        }
    }
}

// Function to change the brightness and contrast of the image
void adjust_brightness_contrast(int brightness, int contrast) {
    // Calculate the adjustment factor
    float factor = (259 * (contrast + 255)) / (255 * (259 - contrast));

    // Adjust the brightness and contrast of each pixel
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            for (int k = 0; k < CHANNELS; k++) {
                image[i][j][k] = image[i][j][k] * factor + brightness;
            }
        }
    }
}

// Function to print the image to a file
void print_image(char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        return;
    }

    // Write the image data to the file
    fwrite(image, sizeof(image), 1, fp);

    // Close the file
    fclose(fp);
}

int main() {
    // Read the image data from a file
    FILE *fp = fopen("input.jpg", "rb");
    if (fp == NULL) {
        printf("Error opening file input.jpg\n");
        return 1;
    }

    fread(image, sizeof(image), 1, fp);

    // Close the file
    fclose(fp);

    // Flip the image vertically
    flip_vertical();

    // Adjust the brightness and contrast of the image
    adjust_brightness_contrast(50, 20);

    // Print the image to a file
    print_image("output.jpg");

    return 0;
}