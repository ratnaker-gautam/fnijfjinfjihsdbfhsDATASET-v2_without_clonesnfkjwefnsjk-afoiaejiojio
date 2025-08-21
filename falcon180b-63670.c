//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

// Function to flip an image
void flip_image(uint8_t* image, int width, int height) {
    for (int i = 0; i < height / 2; i++) {
        for (int j = 0; j < width; j++) {
            int top_left = (i * width) + j;
            int bottom_right = ((height - i - 1) * width) + j;
            uint8_t temp = image[top_left];
            image[top_left] = image[bottom_right];
            image[bottom_right] = temp;
        }
    }
}

// Function to change brightness/contrast of an image
void change_brightness_contrast(uint8_t* image, int width, int height, int brightness, int contrast) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int pixel_value = image[i * width + j];
            int new_pixel_value = ((pixel_value * contrast) / 100) + brightness;
            if (new_pixel_value > 255) {
                new_pixel_value = 255;
            } else if (new_pixel_value < 0) {
                new_pixel_value = 0;
            }
            image[i * width + j] = new_pixel_value;
        }
    }
}

int main() {
    uint8_t* image = (uint8_t*)malloc(100 * 100 * sizeof(uint8_t));
    if (image == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    // Initialize the image with some random values
    for (int i = 0; i < 100 * 100; i++) {
        image[i] = rand() % 256;
    }

    // Flip the image
    flip_image(image, 100, 100);

    // Change brightness/contrast of the image
    change_brightness_contrast(image, 100, 100, 50, 150);

    // Print the modified image
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%d ", image[i * 100 + j]);
        }
        printf("\n");
    }

    free(image);
    return 0;
}