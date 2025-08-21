//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_DEPTH 8

typedef struct {
    int x;
    int y;
    int color;
} Pixel;

void drawPixel(Pixel *screen, int x, int y, int color) {
    screen[(y * WIDTH) + x].color = color;
}

int getPixelColor(Pixel *screen, int x, int y) {
    return screen[(y * WIDTH) + x].color;
}

void setPixelColor(Pixel *screen, int x, int y, int color) {
    screen[(y * WIDTH) + x].color = color;
}

int getIterations(double x, double y) {
    double real = 0.0;
    double imag = 0.0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && (real * real + imag * imag) < 4.0) {
        double tempReal = real * real - imag * imag + x;
        imag = 2.0 * real * imag + y;
        real = tempReal;
        iterations++;
    }

    return iterations;
}

void generateFractal(Pixel *screen) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (double)x / WIDTH * 3.5 - 2.5;
            double imag = (double)y / HEIGHT * 2.0 - 1.0;

            int color = getIterations(real, imag) % COLOR_DEPTH;
            setPixelColor(screen, x, y, color);
        }
    }
}

void saveImage(Pixel *screen, char *filename) {
    FILE *file = fopen(filename, "wb");

    if (file == NULL) {
        printf("Error: Could not save image to file.\n");
        exit(1);
    }

    fwrite(screen, sizeof(Pixel), WIDTH * HEIGHT, file);

    fclose(file);
}

int main() {
    Pixel *screen = malloc(WIDTH * HEIGHT * sizeof(Pixel));

    if (screen == NULL) {
        printf("Error: Could not allocate memory for screen.\n");
        exit(1);
    }

    generateFractal(screen);

    char filename[256];
    printf("Enter filename to save image: ");
    scanf("%s", filename);

    saveImage(screen, filename);

    free(screen);

    return 0;
}