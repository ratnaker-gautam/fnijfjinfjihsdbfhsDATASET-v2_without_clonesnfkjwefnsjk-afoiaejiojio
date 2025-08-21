//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255

unsigned char image[WIDTH][HEIGHT];
unsigned char flipped_image[WIDTH][HEIGHT];
unsigned char brightened_image[WIDTH][HEIGHT];

void read_image(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error reading image file.\n");
        exit(1);
    }

    fread(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void write_image(char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error writing image file.\n");
        exit(1);
    }

    fwrite(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void flip_image() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH / 2; j++) {
            flipped_image[i][j] = image[i][WIDTH - j - 1];
            flipped_image[i][WIDTH - j - 1] = image[i][j];
        }
    }
}

void brighten_image(int delta) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = image[i][j] + delta;
            if (value > MAX_VALUE) {
                value = MAX_VALUE;
            } else if (value < 0) {
                value = 0;
            }

            brightened_image[i][j] = value;
        }
    }
}

void save_flipped_brightened_image() {
    write_image("flipped_brightened_image.bmp", flipped_image);
    write_image("brightened_image.bmp", brightened_image);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        return 1;
    }

    read_image(argv[1]);
    flip_image();
    brighten_image(50);
    save_flipped_brightened_image();

    return 0;
}