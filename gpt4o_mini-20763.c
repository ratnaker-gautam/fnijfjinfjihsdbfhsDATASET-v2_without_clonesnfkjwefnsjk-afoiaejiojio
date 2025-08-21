//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

void write_ppm(const char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: Could not open file %s for writing\n", filename);
        exit(1);
    }
    
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 1, WIDTH * HEIGHT * 3, fp);
    fclose(fp);
}

void generate_mandelbrot(unsigned char *image) {
    int x, y, iteration;
    double real, imag, real_temp;
    double zoom = 1.0;
    double move_x = 0.0, move_y = 0.0;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            real = 1.5 * (x - WIDTH / 2) / (0.5 * zoom * WIDTH) + move_x;
            imag = (y - HEIGHT / 2) / (0.5 * zoom * HEIGHT) + move_y;
            
            iteration = 0;
            double r2 = real * real;
            double i2 = imag * imag;

            while (r2 + i2 <= 4 && iteration < MAX_ITER) {
                real_temp = r2 - i2 + real;
                imag = 2 * real * imag + imag;
                r2 = real_temp * real_temp;
                i2 = imag * imag;
                iteration++;
            }

            // Set pixel color based on the number of iterations
            int color = 255 - (iteration * 255 / MAX_ITER);
            image[(y * WIDTH + x) * 3 + 0] = color; // Red
            image[(y * WIDTH + x) * 3 + 1] = color; // Green
            image[(y * WIDTH + x) * 3 + 2] = color; // Blue
        }
    }
}

int main() {
    unsigned char *image = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        fprintf(stderr, "Error: Unable to allocate memory for image\n");
        return 1;
    }

    generate_mandelbrot(image);
    write_ppm("mandelbrot.ppm", image);

    free(image);
    printf("Mandelbrot set generated and saved as mandelbrot.ppm!\n");
    
    return 0;
}