//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_PIXELS 10000
#define MAX_COLORS 256

typedef struct pixel {
    int x;
    int y;
    int color;
} Pixel;

typedef struct point {
    double x;
    double y;
} Point;

typedef struct mandelbrot {
    double real;
    double imag;
} Mandelbrot;

void init_random_seed() {
    srand(time(NULL));
}

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void print_pixel(Pixel pixel) {
    printf("Pixel (%d, %d) with color %d\n", pixel.x, pixel.y, pixel.color);
}

void print_pixels(Pixel pixels[], int num_pixels) {
    for (int i = 0; i < num_pixels; i++) {
        print_pixel(pixels[i]);
    }
}

int main() {
    init_random_seed();

    Pixel pixels[MAX_PIXELS];
    int num_pixels = 0;

    for (int i = 0; i < MAX_PIXELS; i++) {
        int x = rand_int(0, WIDTH - 1);
        int y = rand_int(0, HEIGHT - 1);
        int color = rand_int(0, MAX_COLORS - 1);

        if (num_pixels < MAX_PIXELS) {
            pixels[num_pixels++] = (Pixel) {.x = x,.y = y,.color = color};
        }
    }

    print_pixels(pixels, num_pixels);

    return 0;
}