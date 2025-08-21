//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Claude Shannon
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <math.h>

#define WIDTH  640
#define HEIGHT 480

static inline void swap(void* a, void* b, size_t size) {
    char tmp[size];
    memcpy(tmp, a, size);
    memcpy(a, b, size);
    memcpy(b, tmp, size);
}

static inline unsigned char clamp(int32_t value) {
    if (value < 0) {
        return 0;
    } else if (value > 255) {
        return 255;
    } else {
        return (unsigned char)value;
    }
}

void flip_horizontal(uint8_t* image, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width / 2; x++) {
            swap(&image[y * width + x], &image[y * width + width - 1 - x], 1);
        }
    }
}

void flip_vertical(uint8_t* image, int width, int height) {
    for (int y = 0; y < height / 2; y++) {
        for (int x = 0; x < width; x++) {
            swap(&image[(y * width) + x], &image[((height - 1 - y) * width) + x], 1);
        }
    }
}

void change_brightness(uint8_t* image, int width, int height, int brightness) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            image[y * width + x] = clamp(image[y * width + x] + brightness);
        }
    }
}

void change_contrast(uint8_t* image, int width, int height, float contrast) {
    float factor = (259 * (contrast + 255)) / (255 * (259 - contrast));
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            image[y * width + x] = clamp((image[y * width + x] - 128) * factor + 128);
        }
    }
}

int main(void) {
    uint8_t image[WIDTH * HEIGHT];

    // Read the image from a file

    // Flip the image horizontally
    flip_horizontal(image, WIDTH, HEIGHT);

    // Flip the image vertically
    flip_vertical(image, WIDTH, HEIGHT);

    // Change the brightness of the image
    change_brightness(image, WIDTH, HEIGHT, 50);

    // Change the contrast of the image
    change_contrast(image, WIDTH, HEIGHT, 1.5);

    // Write the image to a file

    return 0;
}