//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600

// Function prototypes
void flip_image(uint8_t image[HEIGHT][WIDTH][3]);
void adjust_brightness(uint8_t image[HEIGHT][WIDTH][3], int32_t brightness);
void adjust_contrast(uint8_t image[HEIGHT][WIDTH][3], float contrast);
void write_image(const char* filename, uint8_t image[HEIGHT][WIDTH][3]);

int main() {
    // Initialize a test image (gray gradient)
    uint8_t image[HEIGHT][WIDTH][3];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x][0] = (uint8_t)((x * 255) / WIDTH); // Red channel
            image[y][x][1] = (uint8_t)((y * 255) / HEIGHT); // Green channel
            image[y][x][2] = 128; // Blue channel constant
        }
    }

    // Flip the image
    printf("Flipping the image...\n");
    flip_image(image);

    // Adjust brightness
    int32_t brightness = 50; // Positive is brighter, negative is darker
    printf("Adjusting brightness by %d...\n", brightness);
    adjust_brightness(image, brightness);

    // Adjust contrast
    float contrast = 1.5; // 1.0 means no adjustment
    printf("Adjusting contrast by factor %.2f...\n", contrast);
    adjust_contrast(image, contrast);

    // Write final image
    write_image("output_image.ppm", image);
    printf("Image processing complete. Output saved to 'output_image.ppm'\n");

    return 0;
}

void flip_image(uint8_t image[HEIGHT][WIDTH][3]) {
    uint8_t temp[3];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH / 2; x++) {
            // Swap pixels horizontally
            memcpy(temp, image[y][x], 3);
            memcpy(image[y][x], image[y][WIDTH - 1 - x], 3);
            memcpy(image[y][WIDTH - 1 - x], temp, 3);
        }
    }
}

void adjust_brightness(uint8_t image[HEIGHT][WIDTH][3], int32_t brightness) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            for (int c = 0; c < 3; c++) {
                int32_t new_color = image[y][x][c] + brightness;
                // Clamp values between 0 and 255
                image[y][x][c] = (new_color < 0) ? 0 : (new_color > 255) ? 255 : new_color;
            }
        }
    }
}

void adjust_contrast(uint8_t image[HEIGHT][WIDTH][3], float contrast) {
    float factor = (259 * (contrast + 255)) / (255 * (259 - contrast));
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            for (int c = 0; c < 3; c++) {
                int32_t new_color = factor * (image[y][x][c] - 128) + 128;
                // Clamp values between 0 and 255
                image[y][x][c] = (new_color < 0) ? 0 : (new_color > 255) ? 255 : new_color;
            }
        }
    }
}

void write_image(const char* filename, uint8_t image[HEIGHT][WIDTH][3]) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s for writing.\n", filename);
        exit(EXIT_FAILURE);
    }
    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, sizeof(uint8_t), HEIGHT * WIDTH * 3, file);
    fclose(file);
}