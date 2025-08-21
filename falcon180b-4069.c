//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 256
#define WIDTH 256
#define MAX_VALUE 255
#define MIN_VALUE 0

int main(int argc, char** argv) {
    FILE* fp;
    unsigned char image[HEIGHT][WIDTH];
    unsigned char image_flipped[HEIGHT][WIDTH];
    unsigned char image_brightness[HEIGHT][WIDTH];
    unsigned char image_contrast[HEIGHT][WIDTH];
    int i, j, k;
    float brightness = 1.0;
    float contrast = 1.0;
    float max_value = MAX_VALUE * brightness;
    float min_value = MIN_VALUE * contrast;

    fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    fseek(fp, 54, SEEK_SET);
    fread(image, sizeof(unsigned char), HEIGHT*WIDTH, fp);
    fclose(fp);

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i == HEIGHT/2 && j == WIDTH/2) {
                image_flipped[i][j] = image[i][j];
            } else {
                image_flipped[i][j] = image[HEIGHT-i-1][WIDTH-j-1];
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image_brightness[i][j] = (unsigned char)((image_flipped[i][j] * brightness) + 0.5);
            image_contrast[i][j] = (unsigned char)((image_brightness[i][j] - min_value) * (MAX_VALUE - MIN_VALUE) / (max_value - min_value) + MIN_VALUE);
        }
    }

    fp = fopen("image_flipped.bmp", "wb");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    fwrite(image_flipped, sizeof(unsigned char), HEIGHT*WIDTH, fp);
    fclose(fp);

    fp = fopen("image_brightness.bmp", "wb");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    fwrite(image_brightness, sizeof(unsigned char), HEIGHT*WIDTH, fp);
    fclose(fp);

    fp = fopen("image_contrast.bmp", "wb");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    fwrite(image_contrast, sizeof(unsigned char), HEIGHT*WIDTH, fp);
    fclose(fp);

    return 0;
}