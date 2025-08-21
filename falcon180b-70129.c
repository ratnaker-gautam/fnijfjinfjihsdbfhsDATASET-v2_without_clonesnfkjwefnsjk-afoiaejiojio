//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define HEIGHT 512
#define WIDTH 512

int main() {
    int i, j, k, l;
    unsigned char image[HEIGHT][WIDTH];
    unsigned char watermark[HEIGHT][WIDTH];
    FILE *fp;

    // Read the image file
    fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: could not open image file.\n");
        exit(1);
    }
    fread(image, sizeof(unsigned char), HEIGHT * WIDTH, fp);
    fclose(fp);

    // Convert the image to grayscale
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j] = (image[i][j] >> 1) & 0x7F;
        }
    }

    // Generate the watermark
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            watermark[i][j] = (unsigned char) rand() % 256;
        }
    }

    // Embed the watermark into the image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (watermark[i][j] == 0) {
                image[i][j] = image[i][j] + 1;
            } else {
                image[i][j] = image[i][j] - 1;
            }
        }
    }

    // Save the watermarked image
    fp = fopen("watermarked_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }
    fwrite(image, sizeof(unsigned char), HEIGHT * WIDTH, fp);
    fclose(fp);

    printf("Watermarking completed.\n");

    return 0;
}