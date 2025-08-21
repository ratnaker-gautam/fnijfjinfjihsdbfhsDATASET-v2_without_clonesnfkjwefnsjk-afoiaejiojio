//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

// COLORS!
#define BLACK 0
#define RED 1
#define GREEN 2
#define BLUE 3
#define YELLOW 4
#define MAGENTA 5
#define CYAN 6
#define WHITE 7

// SCREEN SIZE
#define WIDTH 800
#define HEIGHT 600

// MANDELBROT SET STUFF
#define MAX_ITERATIONS 256
#define ZOOM 1.0
#define OFFSET_X 0.0
#define OFFSET_Y 0.0

// FUNCTION DECLARATIONS
int mandelbrot(double complex c);
void render(int **pixels);

int main() {
    // Allocate memory for the pixels
    int **pixels = malloc(HEIGHT * sizeof(int *));
    for (int i = 0; i < HEIGHT; i++) {
        pixels[i] = malloc(WIDTH * sizeof(int));
    }

    // Render the fractal
    render(pixels);

    // Write the pixels to a file
    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            fprintf(fp, "%d %d %d ",
                (pixels[i][j] >> 16) & 0xFF,
                (pixels[i][j] >> 8) & 0xFF,
                pixels[i][j] & 0xFF);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);

    // Free the memory
    for (int i = 0; i < HEIGHT; i++) {
        free(pixels[i]);
    }
    free(pixels);

    return 0;
}

int mandelbrot(double complex c) {
    double complex z = c;
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        z = z * z + c;
        if (cabs(z) > 2.0) {
            return i;
        }
    }
    return MAX_ITERATIONS;
}

void render(int **pixels) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            double complex c = ((double)j - WIDTH / 2) * ZOOM / WIDTH + OFFSET_X + I * ((double)i - HEIGHT / 2) * ZOOM / HEIGHT + OFFSET_Y;
            int iterations = mandelbrot(c);
            pixels[i][j] = (iterations * 255 / MAX_ITERATIONS) << 16;
        }
    }
}