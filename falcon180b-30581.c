//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_VALUE 255

int main(int argc, char **argv) {
    srand(time(NULL));

    int image[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }

    printf("Original Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    int flipped_image[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flipped_image[i][j] = image[HEIGHT - i - 1][WIDTH - j - 1];
        }
    }

    printf("\nFlipped Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    int brightness_contrast_image[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int value = image[i][j] + (MAX_VALUE - image[i][j]) * ((double)rand() / RAND_MAX);
            brightness_contrast_image[i][j] = value > MAX_VALUE? MAX_VALUE : value;
        }
    }

    printf("\nBrightness/Contrast Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", brightness_contrast_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}