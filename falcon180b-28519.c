//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

#define BLACK 0
#define WHITE 1

int image[HEIGHT][WIDTH];

void init() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = WHITE;
        }
    }
}

void flip() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }
}

void change_brightness(int delta) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int new_value = image[i][j] + delta;

            if (new_value > WHITE) {
                new_value = WHITE;
            } else if (new_value < BLACK) {
                new_value = BLACK;
            }

            image[i][j] = new_value;
        }
    }
}

void change_contrast(int delta) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int new_value = (image[i][j] * (256 - delta)) / 256;

            if (new_value > WHITE) {
                new_value = WHITE;
            } else if (new_value < BLACK) {
                new_value = BLACK;
            }

            image[i][j] = new_value;
        }
    }
}

void print_image() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (image[i][j] == WHITE) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    print_image();
    flip();
    print_image();
    change_brightness(50);
    print_image();
    change_contrast(50);
    print_image();
    return 0;
}