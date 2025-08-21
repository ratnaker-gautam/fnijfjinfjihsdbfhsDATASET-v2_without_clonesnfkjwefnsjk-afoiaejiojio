//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

void flip_image(int image[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH-j-1];
            image[i][WIDTH-j-1] = temp;
        }
    }
}

void change_brightness(int image[HEIGHT][WIDTH], int factor) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int val = image[i][j] * factor;
            if (val > 255) {
                val = 255;
            } else if (val < 0) {
                val = 0;
            }
            image[i][j] = val;
        }
    }
}

void change_contrast(int image[HEIGHT][WIDTH], int factor) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int val = (image[i][j] - 128) * factor + 128;
            if (val > 255) {
                val = 255;
            } else if (val < 0) {
                val = 0;
            }
            image[i][j] = val;
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH];
    int i, j;

    // Initialize image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j] = i * WIDTH + j;
        }
    }

    // Flip image
    flip_image(image);

    // Change brightness
    change_brightness(image, 2);

    // Change contrast
    change_contrast(image, 3);

    // Print image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}