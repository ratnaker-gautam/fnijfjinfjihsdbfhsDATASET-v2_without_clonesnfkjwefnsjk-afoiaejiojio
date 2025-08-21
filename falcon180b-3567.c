//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_VALUE 255
#define MIN_VALUE 0

unsigned char image[WIDTH][HEIGHT];
unsigned char flipped_image[WIDTH][HEIGHT];
unsigned char brightened_image[WIDTH][HEIGHT];
unsigned char contrasted_image[WIDTH][HEIGHT];

void generate_random_image() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }
}

void flip_image() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            flipped_image[i][j] = image[WIDTH - i - 1][j];
        }
    }
}

void brighten_image(float factor) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            brightened_image[i][j] = (unsigned char) (image[i][j] * factor);
        }
    }
}

void contrast_image(float factor) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            contrasted_image[i][j] = (unsigned char) (image[i][j] * factor + (MAX_VALUE - factor * MAX_VALUE));
        }
    }
}

void print_image(unsigned char image[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_random_image();
    flip_image();
    brighten_image(1.5);
    contrast_image(2.0);
    printf("Original Image:\n");
    print_image(image);
    printf("Flipped Image:\n");
    print_image(flipped_image);
    printf("Brightened Image:\n");
    print_image(brightened_image);
    printf("Contrasted Image:\n");
    print_image(contrasted_image);
    return 0;
}