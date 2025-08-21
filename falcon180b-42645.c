//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_VALUE 255
#define THRESHOLD 10
#define STEPS 10

int main() {

    // initialize image
    int image[WIDTH][HEIGHT] = {0};

    // initialize watermark
    int watermark[WIDTH][HEIGHT] = {0};

    // initialize threshold
    int threshold[WIDTH][HEIGHT] = {0};

    // initialize steps
    int steps[WIDTH][HEIGHT] = {0};

    // initialize seed
    srand(time(NULL));

    // fill image with random values
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            image[x][y] = rand() % MAX_VALUE;
        }
    }

    // fill watermark with random values
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            watermark[x][y] = rand() % MAX_VALUE;
        }
    }

    // fill threshold with random values
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            threshold[x][y] = rand() % MAX_VALUE;
        }
    }

    // fill steps with random values
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            steps[x][y] = rand() % STEPS;
        }
    }

    // embed watermark into image
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            int value = image[x][y] + watermark[x][y];
            if (value > threshold[x][y]) {
                image[x][y] += steps[x][y];
            } else {
                image[x][y] -= steps[x][y];
            }
        }
    }

    // save image
    FILE *fp = fopen("image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fputc(image[x][y], fp);
        }
    }

    fclose(fp);

    return 0;
}