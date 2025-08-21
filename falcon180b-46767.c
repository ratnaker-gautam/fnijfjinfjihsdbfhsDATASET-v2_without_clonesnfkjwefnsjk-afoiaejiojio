//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int main() {
    int i, j, k;
    unsigned char image[HEIGHT][WIDTH];

    // Read image from file
    FILE *fp;
    fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Cannot open file.\n");
        exit(1);
    }

    fread(image, sizeof(unsigned char), HEIGHT*WIDTH, fp);
    fclose(fp);

    // Flip image horizontally
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH/2; j++) {
            k = j;
            while (k < WIDTH-j-1) {
                unsigned char temp;
                temp = image[i][j];
                image[i][j] = image[i][k];
                image[i][k] = temp;
                k++;
            }
        }
    }

    // Change brightness and contrast
    int brightness = 50;
    int contrast = 30;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = image[i][j];
            value += brightness;
            value = (value * contrast) / 100;
            if (value > 255) {
                value = 255;
            } else if (value < 0) {
                value = 0;
            }
            image[i][j] = value;
        }
    }

    // Save modified image to file
    fp = fopen("modified_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Cannot create file.\n");
        exit(1);
    }

    fwrite(image, sizeof(unsigned char), HEIGHT*WIDTH, fp);
    fclose(fp);

    printf("Image modified successfully!\n");

    return 0;
}