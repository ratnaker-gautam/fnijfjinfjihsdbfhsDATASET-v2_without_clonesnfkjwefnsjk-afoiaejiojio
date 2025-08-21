//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 500
#define WIDTH 800
#define MAX_ITERATIONS 1000
#define COLOR_COUNT 256

int main() {
    int i, j, k, iterations;
    double x, y, real, imag, temp;
    unsigned char color;
    FILE *fp;

    fp = fopen("fractal.bmp", "wb");
    if (fp == NULL) {
        printf("Error creating file\n");
        exit(1);
    }

    // Write BMP header
    fputc(0x42, fp); // 'B'
    fputc(0x4d, fp); // 'M'
    fputc(54, fp); // file size (54 bytes)
    fputc(0, fp); // reserved
    fputc(0, fp); // reserved
    fputc(0, fp); // reserved
    fputc(40, fp); // offset to pixel data
    fputc(HEIGHT, fp); // image height
    fputc(WIDTH, fp); // image width
    fputc(1, fp); // number of planes
    fputc(24, fp); // bits per pixel
    fputc(0, fp); // compression method
    fputc(0, fp); // image size
    fputc(0, fp); // horizontal resolution
    fputc(0, fp); // vertical resolution
    fputc(0, fp); // number of colors
    fputc(COLOR_COUNT, fp); // number of important colors

    // Generate fractal
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            x = (double)j / WIDTH * 3.5 - 2.5;
            y = (double)i / HEIGHT * 2.0 - 1.0;
            real = 0.0;
            imag = 0.0;
            iterations = 0;

            while (iterations < MAX_ITERATIONS && real * real + imag * imag < 4.0) {
                temp = real * real - imag * imag + x;
                imag = 2.0 * real * imag + y;
                real = temp;
                iterations++;
            }

            color = (unsigned char)iterations % COLOR_COUNT;
            fputc(color, fp);
            fputc(color, fp);
            fputc(color, fp);
        }
    }

    // Write BMP footer
    fputc(0x00, fp); // end of file
    fclose(fp);

    printf("Fractal generated successfully\n");

    return 0;
}