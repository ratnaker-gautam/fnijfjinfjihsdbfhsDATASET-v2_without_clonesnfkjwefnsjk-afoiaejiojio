//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

int image[WIDTH][HEIGHT];
int flipped_image[WIDTH][HEIGHT];
int bright_image[WIDTH][HEIGHT];
int contrast_image[WIDTH][HEIGHT];

void generate_random_image() {
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }
}

void flip_image() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            flipped_image[i][j] = image[WIDTH - i - 1][HEIGHT - j - 1];
        }
    }
}

void adjust_brightness(int factor) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            bright_image[i][j] = image[i][j] + factor;
            if (bright_image[i][j] > 255) {
                bright_image[i][j] = 255;
            } else if (bright_image[i][j] < 0) {
                bright_image[i][j] = 0;
            }
        }
    }
}

void adjust_contrast(int factor) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            contrast_image[i][j] = (image[i][j] * factor) / 256;
            if (contrast_image[i][j] > 255) {
                contrast_image[i][j] = 255;
            } else if (contrast_image[i][j] < 0) {
                contrast_image[i][j] = 0;
            }
        }
    }
}

void print_image(int image[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

int main() {
    generate_random_image();

    flip_image();

    adjust_brightness(50);

    adjust_contrast(150);

    print_image(image);

    print_image(flipped_image);

    print_image(bright_image);

    print_image(contrast_image);

    return 0;
}