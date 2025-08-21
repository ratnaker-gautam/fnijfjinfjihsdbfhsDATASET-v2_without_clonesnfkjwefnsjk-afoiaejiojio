//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100

int main() {
    srand(time(NULL));
    int image[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    //Flip Image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - 1 - j];
            image[i][WIDTH - 1 - j] = temp;
        }
    }

    //Change Brightness
    int brightness = rand() % 256;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] += brightness;
            if (image[i][j] > 255) {
                image[i][j] = 255;
            } else if (image[i][j] < 0) {
                image[i][j] = 0;
            }
        }
    }

    //Change Contrast
    int contrast = rand() % 256;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int temp = (image[i][j] * contrast) / 256;
            image[i][j] = temp;
        }
    }

    //Print Image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}