//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100
#define MAX_VALUE 255

unsigned char image[HEIGHT][WIDTH];
unsigned char flippedImage[HEIGHT][WIDTH];
unsigned char brighterImage[HEIGHT][WIDTH];
unsigned char darkerImage[HEIGHT][WIDTH];

void generateRandomImage() {
    srand(time(0));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }
}

void flipImage() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flippedImage[i][j] = image[HEIGHT - i - 1][j];
        }
    }
}

void adjustBrightness(int factor) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            brighterImage[i][j] = image[i][j] + factor;
            if (brighterImage[i][j] > MAX_VALUE) {
                brighterImage[i][j] = MAX_VALUE;
            }
        }
    }
}

void adjustContrast(int factor) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            darkerImage[i][j] = image[i][j] - factor;
            if (darkerImage[i][j] < 0) {
                darkerImage[i][j] = 0;
            }
        }
    }
}

void printImage(unsigned char image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

int main() {
    generateRandomImage();
    flipImage();
    adjustBrightness(50);
    adjustContrast(25);

    printf("Original Image:\n");
    printImage(image);

    printf("\nFlipped Image:\n");
    printImage(flippedImage);

    printf("\nBrighter Image:\n");
    printImage(brighterImage);

    printf("\nDarker Image:\n");
    printImage(darkerImage);

    return 0;
}