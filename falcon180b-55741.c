//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 500
#define HEIGHT 500
#define MAX_VALUE 255

int main() {
    srand(time(NULL));
    int image[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }

    int flippedImage[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flippedImage[i][j] = image[(HEIGHT - i - 1)][(WIDTH - j - 1)];
        }
    }

    int brightness = rand() % (MAX_VALUE / 2) + 1;
    int contrast = rand() % (MAX_VALUE / 2) + 1;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int pixel = flippedImage[i][j];
            int newPixel = (pixel * brightness) / MAX_VALUE + contrast;

            if (newPixel > MAX_VALUE) {
                newPixel = MAX_VALUE;
            } else if (newPixel < 0) {
                newPixel = 0;
            }

            flippedImage[i][j] = newPixel;
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", flippedImage[i][j]);
        }
        printf("\n");
    }

    return 0;
}