//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define IMAGE_WIDTH 100
#define IMAGE_HEIGHT 100

int image[IMAGE_WIDTH][IMAGE_HEIGHT];

void generateImage() {
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            int value = (int) (rand() % 256);
            image[i][j] = value;
        }
    }
}

void printImage() {
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

void flipImage() {
    for (int i = 0; i < IMAGE_HEIGHT; i++) {
        for (int j = 0; j < IMAGE_WIDTH; j++) {
            int newX = IMAGE_WIDTH - j - 1;
            int newY = IMAGE_HEIGHT - i - 1;
            image[newX][newY] = image[j][i];
        }
    }
}

void changeBrightness(int delta) {
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            int value = image[i][j];
            int newValue = value + delta;
            if (newValue < 0) {
                newValue = 0;
            } else if (newValue > 255) {
                newValue = 255;
            }
            image[i][j] = newValue;
        }
    }
}

void changeContrast(int factor) {
    int max = 0;
    int min = 255;
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            int value = image[i][j];
            if (value > max) {
                max = value;
            } else if (value < min) {
                min = value;
            }
        }
    }
    int range = max - min;
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            int value = image[i][j];
            int newValue = (value - min) * factor + min;
            if (newValue < 0) {
                newValue = 0;
            } else if (newValue > 255) {
                newValue = 255;
            }
            image[i][j] = newValue;
        }
    }
}

int main() {
    generateImage();
    printImage();

    flipImage();
    printf("Flipped image:\n");
    printImage();

    changeBrightness(50);
    printf("Increased brightness by 50:\n");
    printImage();

    changeContrast(2);
    printf("Increased contrast by 2:\n");
    printImage();

    return 0;
}