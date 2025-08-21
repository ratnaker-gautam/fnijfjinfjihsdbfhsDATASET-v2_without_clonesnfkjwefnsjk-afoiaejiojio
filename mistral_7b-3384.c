//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000
#define ZOOM 2.5
#define CX 0.0
#define CY 0.0

typedef complex double cplx;

void mandelbrot(int x, int y, int *buf) {
    cplx z = 0.0;
    cplx c = CX + I * CY;
    int i;

    for (i = 0; i < MAX_ITER; i++) {
        z = z * z + c;
        if (cabs(z) > 2.0) {
            buf[y * WIDTH + x] = i;
            break;
        }
    }
}

int main() {
    clock_t start;
    int i, j, *buffer;

    start = clock();

    buffer = calloc(WIDTH * HEIGHT, sizeof(int));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int x = (j - WIDTH / 2) * ZOOM / WIDTH + CX;
            int y = (i - HEIGHT / 2) * ZOOM / HEIGHT + CY;

            mandelbrot(x, y, buffer + i * WIDTH + j);
        }
    }

    FILE *fp = fopen("cyberpunk_fractal.bmp", "wb");

    fputc('B', fp);
    fputc('M', fp);

    fputc(54, fp);
    fputc(0, fp);

    fputc(40, fp);

    fputc(WIDTH, fp);
    fputc(HEIGHT, fp);

    fputc(1, fp);
    fputc(24, fp);

    fputc(0, fp);
    fputc(0, fp);

    fputc(28, fp);

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int color = buffer[i * WIDTH + j];
            int r = color & 0x1f;
            int g = (color >> 5) & 0x3f;
            int b = (color >> 11) & 0x1f;

            fputc(r << 3, fp);
            fputc(g << 3, fp);
            fputc(b << 3, fp);
        }
    }

    fclose(fp);

    printf("Generated Cyberpunk Fractal image in %f seconds.\n",
           (double)(clock() - start) / CLOCKS_PER_SEC);

    free(buffer);

    return 0;
}