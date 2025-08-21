//Falcon2-11B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

void flip_image(int* image, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int temp = image[x * height + y];
            image[x * height + y] = image[(width - 1 - x) * height + (height - 1 - y)];
            image[(width - 1 - x) * height + (height - 1 - y)] = temp;
        }
    }
}

void change_brightness_contrast(int* image, int width, int height, float contrast, float brightness) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int pixel = image[(x * height + y) * 3];
            int r = pixel * brightness;
            int g = pixel * brightness;
            int b = pixel * brightness;
            int new_pixel = (r + g + b) * contrast;
            image[(x * height + y) * 3] = new_pixel;
        }
    }
}

int main() {
    srand(time(NULL));
    int width = 500;
    int height = 500;
    int image[width * height * 3];

    for (int i = 0; i < width * height * 3; i++) {
        image[i] = rand() % 256;
    }

    flip_image(image, width, height);
    change_brightness_contrast(image, width, height, 1.5, 1.2);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            printf("%d ", image[(x * height + y) * 3]);
        }
        printf("\n");
    }

    return 0;
}