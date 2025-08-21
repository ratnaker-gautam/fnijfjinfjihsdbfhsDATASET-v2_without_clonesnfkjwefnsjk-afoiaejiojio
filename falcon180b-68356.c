//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_VALUE 255

unsigned char image[HEIGHT][WIDTH];
unsigned char flipped_image[HEIGHT][WIDTH];

void init_image() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }
}

void flip_image() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flipped_image[i][j] = image[HEIGHT - i - 1][j];
        }
    }
}

void change_brightness(int delta) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int value = image[i][j];
            value += delta;
            if (value < 0) {
                value = 0;
            } else if (value > MAX_VALUE) {
                value = MAX_VALUE;
            }
            flipped_image[i][j] = value;
        }
    }
}

void change_contrast(int delta) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int value = image[i][j];
            value += delta;
            if (value < 0) {
                value = 0;
            } else if (value > MAX_VALUE) {
                value = MAX_VALUE;
            }
            flipped_image[i][j] = value;
        }
    }
}

void print_image(unsigned char image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

int main() {
    init_image();
    flip_image();
    change_brightness(50);
    change_contrast(100);
    print_image(flipped_image);
    return 0;
}