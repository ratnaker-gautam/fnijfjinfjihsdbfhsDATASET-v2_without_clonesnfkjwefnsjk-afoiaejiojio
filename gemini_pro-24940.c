//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

// Function to flip an image horizontally
void flip_horizontal(int *image, int width, int height) {
    int i, j;
    for (j = 0; j < height; j++) {
        for (i = 0; i < width / 2; i++) {
            int temp = image[j * width + i];
            image[j * width + i] = image[j * width + (width - i - 1)];
            image[j * width + (width - i - 1)] = temp;
        }
    }
}

// Function to flip an image vertically
void flip_vertical(int *image, int width, int height) {
    int i, j;
    for (i = 0; i < width; i++) {
        for (j = 0; j < height / 2; j++) {
            int temp = image[j * width + i];
            image[j * width + i] = image[(height - j - 1) * width + i];
            image[(height - j - 1) * width + i] = temp;
        }
    }
}

// Function to change the brightness of an image
void change_brightness(int *image, int width, int height, int brightness) {
    int i, j;
    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            image[j * width + i] += brightness;
            if (image[j * width + i] > 255) {
                image[j * width + i] = 255;
            } else if (image[j * width + i] < 0) {
                image[j * width + i] = 0;
            }
        }
    }
}

// Function to change the contrast of an image
void change_contrast(int *image, int width, int height, int contrast) {
    int i, j;
    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            image[j * width + i] = (image[j * width + i] - 128) * contrast + 128;
            if (image[j * width + i] > 255) {
                image[j * width + i] = 255;
            } else if (image[j * width + i] < 0) {
                image[j * width + i] = 0;
            }
        }
    }
}

// Main function
int main() {
    // Define the original image
    int image[100 * 100];
    int width = 100;
    int height = 100;

    // Flip the image horizontally
    flip_horizontal(image, width, height);

    // Flip the image vertically
    flip_vertical(image, width, height);

    // Change the brightness of the image
    change_brightness(image, width, height, 50);

    // Change the contrast of the image
    change_contrast(image, width, height, 2);

    // Save the modified image to a file
    FILE *fp = fopen("modified_image.bmp", "wb");
    fwrite(image, sizeof(int), width * height, fp);
    fclose(fp);

    return 0;
}