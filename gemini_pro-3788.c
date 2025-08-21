//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Dennis Ritchie
#include <stdio.h>
#include <complex.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 256

static double cxmin = -2.5, cxmax = 1.5, cymin = -1.5, cymax = 1.5;
static int colors[MAX_ITER];
static char buf[WIDTH * HEIGHT];

static int escape_time(double complex c) {
    double complex z = 0;
    int i;

    for (i = 0; cabs(z) < 2 && i < MAX_ITER; i++) {
        z = z * z + c;
    }

    return i;
}

static void draw(int width, int height) {
    int x, y;
    double cx, cy, scale;

    scale = (cxmax - cxmin) / width;

    for (y = 0; y < height; y++) {
        cy = cymin + y * scale;

        for (x = 0; x < width; x++) {
            cx = cxmin + x * scale;
            buf[y * width + x] = colors[escape_time(cx + cy * I)];
        }
    }
}

static void init_colors() {
    int i;

    for (i = 0; i < MAX_ITER; i++) {
        colors[i] = (int) (255 * (1 - sqrt(i / (double) MAX_ITER)));
    }
}

int main() {
    time_t start, end;
    double time_taken;

    init_colors();

    start = time(NULL);
    draw(WIDTH, HEIGHT);
    end = time(NULL);

    time_taken = difftime(end, start);
    printf("Time taken: %f seconds\n", time_taken);

    fwrite(buf, sizeof(char), WIDTH * HEIGHT, stdout);

    return 0;
}