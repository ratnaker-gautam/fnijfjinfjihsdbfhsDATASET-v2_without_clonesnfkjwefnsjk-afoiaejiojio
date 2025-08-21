//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 512
#define HEIGHT 512

unsigned char image[HEIGHT][WIDTH];

void load_image(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error opening file %s\n", filename);
        exit(1);
    }

    fread(image, sizeof(image), 1, file);
    fclose(file);
}

void save_image(const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error opening file %s\n", filename);
        exit(1);
    }

    fwrite(image, sizeof(image), 1, file);
    fclose(file);
}

void flip_image_horizontal() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            unsigned char temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }
}

void flip_image_vertical() {
    for (int i = 0; i < HEIGHT / 2; i++) {
        for (int j = 0; j < WIDTH; j++) {
            unsigned char temp = image[i][j];
            image[i][j] = image[HEIGHT - i - 1][j];
            image[HEIGHT - i - 1][j] = temp;
        }
    }
}

void change_brightness(int value) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] += value;
            if (image[i][j] > 255) {
                image[i][j] = 255;
            } else if (image[i][j] < 0) {
                image[i][j] = 0;
            }
        }
    }
}

void change_contrast(int value) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = (image[i][j] - 128) * value + 128;
            if (image[i][j] > 255) {
                image[i][j] = 255;
            } else if (image[i][j] < 0) {
                image[i][j] = 0;
            }
        }
    }
}

int main() {
    load_image("image.bmp");

    flip_image_horizontal();
    flip_image_vertical();
    change_brightness(50);
    change_contrast(1.5);

    save_image("processed_image.bmp");

    return 0;
}