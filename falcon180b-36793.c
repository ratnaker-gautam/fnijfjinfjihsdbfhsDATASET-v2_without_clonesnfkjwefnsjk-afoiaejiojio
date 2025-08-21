//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define HEIGHT 100
#define WIDTH 100

// Function prototypes
void flip_image(int image[HEIGHT][WIDTH]);
void change_brightness(int image[HEIGHT][WIDTH], int brightness);
void change_contrast(int image[HEIGHT][WIDTH], int contrast);

int main() {
    // Initialize the image with random values
    int image[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image
    flip_image(image);

    // Change the brightness
    int brightness = 50;
    change_brightness(image, brightness);

    // Change the contrast
    int contrast = 2;
    change_contrast(image, contrast);

    // Print the final image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void flip_image(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }
}

void change_brightness(int image[HEIGHT][WIDTH], int brightness) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int new_value = (image[i][j] + brightness) % 256;
            image[i][j] = new_value;
        }
    }
}

void change_contrast(int image[HEIGHT][WIDTH], int contrast) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int new_value = ((image[i][j] * contrast) / 100) % 256;
            image[i][j] = new_value;
        }
    }
}