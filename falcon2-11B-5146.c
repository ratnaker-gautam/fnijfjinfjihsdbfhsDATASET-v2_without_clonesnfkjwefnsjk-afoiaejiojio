//Falcon2-11B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to flip an image horizontally
void flip_horizontally(int height, int width, int* image) {
    int temp;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            temp = image[j + width - 1 - i];
            image[j + width - 1 - i] = image[j + i];
            image[j + i] = temp;
        }
    }
}

// Function to change brightness of an image
void change_brightness(int height, int width, int* image, float factor) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            image[j + i * width] *= factor;
        }
    }
}

// Function to change contrast of an image
void change_contrast(int height, int width, int* image, float factor) {
    float min = 255.0;
    float max = 0.0;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            float pixel = image[j + i * width];
            if (pixel < min) {
                min = pixel;
            }
            if (pixel > max) {
                max = pixel;
            }
        }
    }
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            float pixel = image[j + i * width];
            image[j + i * width] = (pixel - min) * factor + max;
        }
    }
}

int main() {
    int height = 3;
    int width = 3;
    int image[height * width];
    int* pImage = image;

    // Initialize image with some values
    for (int i = 0; i < height * width; i++) {
        image[i] = 100 * i % 256;
    }

    // Flip the image horizontally
    flip_horizontally(height, width, pImage);

    // Change the brightness of the image
    change_brightness(height, width, pImage, 1.5);

    // Change the contrast of the image
    change_contrast(height, width, pImage, 1.2);

    // Print the modified image
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d ", image[j + i * width]);
        }
        printf("\n");
    }

    return 0;
}