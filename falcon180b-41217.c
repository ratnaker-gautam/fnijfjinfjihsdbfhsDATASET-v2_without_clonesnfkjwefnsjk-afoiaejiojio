//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

int main() {

    int image[HEIGHT][WIDTH];

    // Load image
    FILE* file = fopen("image.raw", "rb");
    if (file == NULL) {
        printf("Error: Could not open image file.\n");
        exit(1);
    }

    fread(image, sizeof(int), WIDTH * HEIGHT, file);
    fclose(file);

    // Flip image horizontally
    int flipped_image[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flipped_image[i][j] = image[i][WIDTH - j - 1];
        }
    }

    // Change brightness and contrast
    int brightness = 50;
    int contrast = 20;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int value = flipped_image[i][j];
            value += brightness;
            value += (contrast * (value - 128));
            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }
            flipped_image[i][j] = value;
        }
    }

    // Save flipped image
    FILE* output_file = fopen("flipped_image.raw", "wb");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }

    fwrite(flipped_image, sizeof(int), WIDTH * HEIGHT, output_file);
    fclose(output_file);

    printf("Flipped image saved to flipped_image.raw.\n");

    return 0;
}