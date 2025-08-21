//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_VALUE 255
#define MIN_VALUE 0

int main(int argc, char *argv[]) {
    srand(time(NULL));
    int image[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        }
    }

    // Flip the image horizontally
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][HEIGHT - j - 1];
            image[i][HEIGHT - j - 1] = temp;
        }
    }

    // Change the brightness of the image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] += 50;
            if (image[i][j] > MAX_VALUE) {
                image[i][j] = MAX_VALUE;
            } else if (image[i][j] < MIN_VALUE) {
                image[i][j] = MIN_VALUE;
            }
        }
    }

    // Change the contrast of the image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int temp = image[i][j];
            image[i][j] = (temp * 2) - MAX_VALUE;
            if (image[i][j] > MAX_VALUE) {
                image[i][j] = MAX_VALUE;
            } else if (image[i][j] < MIN_VALUE) {
                image[i][j] = MIN_VALUE;
            }
        }
    }

    // Print the modified image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}