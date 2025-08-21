//Falcon2-11B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void flip_image(int* image, int width, int height) {
    int temp;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            temp = image[j * width + i];
            image[j * width + i] = image[width * height - 1 - (j * height + i)];
            image[width * height - 1 - (j * height + i)] = temp;
        }
    }
}

void change_brightness(int* image, int width, int height, double factor) {
    double brightness_factor = pow(factor, 1.0/3.0);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            image[j * width + i] = (int)(image[j * width + i] * brightness_factor);
        }
    }
}

void change_contrast(int* image, int width, int height, double factor) {
    double contrast_factor = pow(factor, 1.0/3.0);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            image[j * width + i] = (int)(image[j * width + i] * contrast_factor);
        }
    }
}

int main() {
    int image[100][100];

    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            image[i][j] = i * 100 + j;
        }
    }

    flip_image(image, 100, 100);
    change_brightness(image, 100, 100, 1.2);
    change_contrast(image, 100, 100, 1.5);

    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}