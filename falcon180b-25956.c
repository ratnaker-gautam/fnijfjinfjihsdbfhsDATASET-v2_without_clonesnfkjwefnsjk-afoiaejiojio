//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

int main() {
    int image[WIDTH][HEIGHT];
    int flipped_image[WIDTH][HEIGHT];
    int brightness = 0;
    int contrast = 0;
    int max_value = 255;
    int min_value = 0;

    // Load image
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            image[x][y] = rand() % max_value;
        }
    }

    // Flip image
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            flipped_image[x][y] = image[WIDTH - x][HEIGHT - y];
        }
    }

    // Adjust brightness and contrast
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            int value = flipped_image[x][y];

            value += brightness;

            if (value > max_value) {
                value = max_value;
            } else if (value < min_value) {
                value = min_value;
            }

            value = (value - min_value) * contrast + min_value;

            flipped_image[x][y] = value;
        }
    }

    // Save flipped and adjusted image
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            printf("%d ", flipped_image[x][y]);
        }
        printf("\n");
    }

    return 0;
}