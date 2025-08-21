//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 500
#define WIDTH 500

int main() {
    int x, y;
    unsigned char image[HEIGHT][WIDTH];
    FILE *fp;
    int brightness, contrast;
    int new_brightness, new_contrast;

    // Read image from file
    fp = fopen("image.jpg", "rb");
    if (fp == NULL) {
        printf("Error: Could not open image file.\n");
        exit(1);
    }
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            fread(&image[y][x], sizeof(unsigned char), 1, fp);
        }
    }
    fclose(fp);

    // Flip image horizontally
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH / 2; x++) {
            unsigned char temp = image[y][x];
            image[y][x] = image[y][WIDTH - x - 1];
            image[y][WIDTH - x - 1] = temp;
        }
    }

    // Adjust brightness and contrast
    printf("Enter brightness (0-100): ");
    scanf("%d", &brightness);
    printf("Enter contrast (0-100): ");
    scanf("%d", &contrast);

    new_brightness = (brightness + 100) * 255 / 200;
    new_contrast = (contrast + 100) * 255 / 200;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int value = image[y][x];
            value = (value * new_contrast) / 255 + 128;
            value = (value * new_brightness) / 255;
            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }
            image[y][x] = (unsigned char) value;
        }
    }

    // Save modified image to file
    fp = fopen("modified_image.jpg", "wb");
    if (fp == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            fwrite(&image[y][x], sizeof(unsigned char), 1, fp);
        }
    }
    fclose(fp);

    printf("Image processing completed successfully!\n");
    return 0;
}