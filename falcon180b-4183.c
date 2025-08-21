//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

// Function to flip the image
void flip(int image[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }
}

// Function to change brightness/contrast
void change_brightness_contrast(int image[HEIGHT][WIDTH], float brightness, float contrast) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = image[i][j];
            int new_value = (int) ((value * brightness) + ((255 - value) * contrast));
            if (new_value < 0) {
                new_value = 0;
            } else if (new_value > 255) {
                new_value = 255;
            }
            image[i][j] = new_value;
        }
    }
}

// Function to display the image
void display_image(int image[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int image[HEIGHT][WIDTH];

    // Initialize the image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = i * WIDTH + j;
        }
    }

    // Flip the image
    flip(image);

    // Change brightness/contrast
    float brightness = 1.5;
    float contrast = 1.2;
    change_brightness_contrast(image, brightness, contrast);

    // Display the image
    printf("Original image:\n");
    display_image(image);

    printf("\nFlipped image:\n");
    flip(image);
    display_image(image);

    printf("\nBrightness/contrast adjusted image:\n");
    display_image(image);

    return 0;
}