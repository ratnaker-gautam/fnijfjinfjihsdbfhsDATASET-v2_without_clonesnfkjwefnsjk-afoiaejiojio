//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_PIXELS 10000
#define PIXEL_SIZE 3

int main() {
    srand(time(NULL));
    int pixels[MAX_PIXELS];
    int num_pixels = 0;
    int i, j, x, y, r, g, b;
    FILE *fp;

    // Generate random pixels
    for (i = 0; i < MAX_PIXELS; i++) {
        r = rand() % 256;
        g = rand() % 256;
        b = rand() % 256;
        pixels[i] = (r << 16) | (g << 8) | b;
    }

    // Create image file
    fp = fopen("image.bmp", "wb");
    if (fp == NULL) {
        printf("Error creating image file.\n");
        exit(1);
    }

    // Write BMP file header
    fwrite("BM", 2, 1, fp);
    fwrite(&(int){0}, 4, 1, fp);
    fwrite(&(int){WIDTH * PIXEL_SIZE}, 4, 1, fp);
    fwrite(&(int){HEIGHT}, 4, 1, fp);
    fwrite(&(int){1}, 2, 1, fp);
    fwrite(&(int){24}, 2, 1, fp);

    // Write pixel data
    for (y = HEIGHT - 1; y >= 0; y--) {
        for (x = 0; x < WIDTH; x++) {
            i = y * WIDTH + x;
            if (i < num_pixels) {
                r = (pixels[i] >> 16) & 0xff;
                g = (pixels[i] >> 8) & 0xff;
                b = pixels[i] & 0xff;
                fwrite(&b, 1, 1, fp);
                fwrite(&g, 1, 1, fp);
                fwrite(&r, 1, 1, fp);
            } else {
                fwrite(&(char){0}, 1, 1, fp);
                fwrite(&(char){0}, 1, 1, fp);
                fwrite(&(char){0}, 1, 1, fp);
            }
        }
    }

    // Close image file
    fclose(fp);

    printf("Image generated successfully.\n");
    return 0;
}