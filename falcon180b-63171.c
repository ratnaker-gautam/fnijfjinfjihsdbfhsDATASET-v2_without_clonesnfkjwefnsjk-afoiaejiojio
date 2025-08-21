//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

void fractal(int x, int y, int iterations) {
    double real = x / WIDTH * 3.0 - 2.0;
    double imag = y / HEIGHT * 2.0 - 1.0;
    double zx = 0, zy = 0;

    for (int i = 0; i < iterations; i++) {
        double temp = zx * zx - zy * zy + real;
        zy = 2.0 * zx * zy + imag;
        zx = temp;

        if (zx * zx + zy * zy > 4.0) {
            break;
        }
    }

    int color = iterations % 8;

    switch (color) {
        case 0:
            printf("  ");
            break;
        case 1:
            printf(". ");
            break;
        case 2:
            printf(".. ");
            break;
        case 3:
            printf("... ");
            break;
        case 4:
            printf(".... ");
            break;
        case 5:
            printf("..... ");
            break;
        case 6:
            printf("...... ");
            break;
        case 7:
            printf("....... ");
            break;
    }
}

int main(int argc, char *argv[]) {
    FILE *fp = fopen("fractal.pbm", "wb");

    if (fp == NULL) {
        printf("Error: Could not create file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fractal(x, y, MAX_ITERATIONS);
        }
    }

    fclose(fp);

    printf("Fractal generated successfully!\n");

    return 0;
}