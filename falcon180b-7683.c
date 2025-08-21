//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 1000
#define HEIGHT 1000
#define MAX_ITERATIONS 1000
#define THRESHOLD 4.0

int mandelbrot(int x, int y) {
    int iter = 0;
    double real = 0.0, imag = 0.0;
    while (iter < MAX_ITERATIONS && pow(real, 2.0) + pow(imag, 2.0) < THRESHOLD) {
        double temp_real = real * real - imag * imag + x;
        imag = 2.0 * real * imag + y;
        real = temp_real;
        iter++;
    }
    return iter;
}

void generate_art(char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: cannot open file %s\n", filename);
        exit(1);
    }

    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int color = mandelbrot(x, y);
            fputc(color % 8 + 30, fp);
        }
    }

    fclose(fp);
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char* filename = argv[1];
    generate_art(filename);

    printf("Art generated and saved to file %s\n", filename);
    return 0;
}