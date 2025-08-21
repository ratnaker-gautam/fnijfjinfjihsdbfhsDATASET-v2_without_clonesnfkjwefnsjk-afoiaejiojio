//Falcon2-11B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

void flipImage(int *image, int width, int height) {
    int temp;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            temp = image[i * width + j];
            image[i * width + j] = image[width - 1 - i * width + j];
            image[width - 1 - i * width + j] = temp;
        }
    }
}

void changeBrightness(int *image, int width, int height, float factor) {
    float maxValue = 0;
    float minValue = 0;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            float value = (float) image[i * width + j];
            if (maxValue < value) {
                maxValue = value;
            }
            if (minValue > value) {
                minValue = value;
            }
        }
    }

    float delta = maxValue - minValue;
    float newMinValue = minValue - factor * delta;
    float newMaxValue = maxValue + factor * delta;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            float value = (float) image[i * width + j];
            image[i * width + j] = (int) (value * (newMaxValue - newMinValue) + newMinValue);
        }
    }
}

void changeContrast(int *image, int width, int height, float factor) {
    float maxValue = 0;
    float minValue = 0;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            float value = (float) image[i * width + j];
            if (maxValue < value) {
                maxValue = value;
            }
            if (minValue > value) {
                minValue = value;
            }
        }
    }

    float delta = maxValue - minValue;
    float newMinValue = minValue - factor * delta;
    float newMaxValue = maxValue + factor * delta;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            float value = (float) image[i * width + j];
            image[i * width + j] = (int) (value * (newMaxValue - newMinValue) + newMinValue);
        }
    }
}

int main() {
    int image[20][20];

    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            image[i][j] = rand() % 256;
        }
    }

    printf("Original image:\n");
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    flipImage(image, 20, 20);
    printf("\nFlipped image:\n");
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    changeBrightness(image, 20, 20, 0.5);
    printf("\nBrightness increased by 50%:\n");
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    changeContrast(image, 20, 20, 0.5);
    printf("\nContrast increased by 50%:\n");
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}