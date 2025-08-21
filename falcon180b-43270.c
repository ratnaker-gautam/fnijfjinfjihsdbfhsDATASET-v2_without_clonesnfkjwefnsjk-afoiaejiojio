//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 256
#define HEIGHT 256

int image[HEIGHT][WIDTH];

void flipImage(int (*image)[WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH-j-1];
            image[i][WIDTH-j-1] = temp;
        }
    }
}

void adjustBrightness(int (*image)[WIDTH], int factor) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = (int) (image[i][j] * factor);
            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }
            image[i][j] = value;
        }
    }
}

void adjustContrast(int (*image)[WIDTH], int factor) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = (int) ((image[i][j] - 128) * factor + 128);
            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }
            image[i][j] = value;
        }
    }
}

int main() {
    srand(time(NULL));

    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    flipImage(image);
    adjustBrightness(image, 1.5);
    adjustContrast(image, 1.2);

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}