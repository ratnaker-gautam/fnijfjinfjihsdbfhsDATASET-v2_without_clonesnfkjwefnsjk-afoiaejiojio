//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <limits.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_VALUE 255

int main() {
    // Initialize the image
    int image[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }

    // Flip the image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][HEIGHT-1-j];
            image[i][HEIGHT-1-j] = temp;
        }
    }

    // Adjust brightness
    int brightness = 50;
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] += brightness;
            if (image[i][j] > MAX_VALUE) {
                image[i][j] = MAX_VALUE;
            } else if (image[i][j] < 0) {
                image[i][j] = 0;
            }
        }
    }

    // Adjust contrast
    int contrast = 50;
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int diff = MAX_VALUE - image[i][j];
            if (diff > contrast) {
                image[i][j] = MAX_VALUE;
            } else if (diff < -contrast) {
                image[i][j] = 0;
            } else {
                image[i][j] += contrast;
            }
        }
    }

    // Save the modified image
    char filename[20];
    sprintf(filename, "modified_image.bmp");
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            fputc(image[j][i], fp);
        }
    }
    fclose(fp);

    return 0;
}