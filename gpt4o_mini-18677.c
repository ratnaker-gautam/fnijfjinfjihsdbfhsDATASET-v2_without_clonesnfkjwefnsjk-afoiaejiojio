//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

void save_ppm(const char *filename, unsigned char *img_data) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("Failed to open file for writing");
        exit(EXIT_FAILURE);
    }
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(img_data, 3, WIDTH * HEIGHT, fp);
    fclose(fp);
}

void mandelbrot(unsigned char *img_data) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            double complex z = 0.0 + 0.0 * I;
            double complex c = real + imag * I;
            int iter;
            for (iter = 0; iter < MAX_ITER && cabs(z) <= 2.0; iter++) {
                z = z * z + c;
            }
            int color = iter == MAX_ITER ? 0 : (iter * 255 / MAX_ITER);
            img_data[(y * WIDTH + x) * 3 + 0] = color;
            img_data[(y * WIDTH + x) * 3 + 1] = color;
            img_data[(y * WIDTH + x) * 3 + 2] = color;
        }
    }
}

void julia(unsigned char *img_data, double complex c) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            double complex z = real + imag * I;
            int iter;
            for (iter = 0; iter < MAX_ITER && cabs(z) <= 2.0; iter++) {
                z = z * z + c;
            }
            int color = iter == MAX_ITER ? 0 : (iter * 255 / MAX_ITER);
            img_data[(y * WIDTH + x) * 3 + 0] = color;
            img_data[(y * WIDTH + x) * 3 + 1] = color;
            img_data[(y * WIDTH + x) * 3 + 2] = 255 - color; // Reverse colors for some variation
        }
    }
}

int main(int argc, char **argv) {
    unsigned char *img_data = malloc(WIDTH * HEIGHT * 3);
    if (!img_data) {
        perror("Failed to allocate memory for image");
        return EXIT_FAILURE;
    }

    if (argc < 2) {
        printf("Usage: %s <mandelbrot|julia> [julia_param]\n", argv[0]);
        free(img_data);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "mandelbrot") == 0) {
        mandelbrot(img_data);
        save_ppm("mandelbrot.ppm", img_data);
        printf("Mandelbrot set saved as mandelbrot.ppm\n");
    } else if (strcmp(argv[1], "julia") == 0) {
        if (argc != 4) {
            printf("Usage: %s julia <real> <imag>\n", argv[0]);
            free(img_data);
            return EXIT_FAILURE;
        }
        double real = atof(argv[2]);
        double imag = atof(argv[3]);
        double complex c = real + imag * I;
        julia(img_data, c);
        save_ppm("julia.ppm", img_data);
        printf("Julia set saved as julia.ppm with c = %f + %fi\n", real, imag);
    } else {
        printf("Invalid option: %s. Use 'mandelbrot' or 'julia'.\n", argv[1]);
        free(img_data);
        return EXIT_FAILURE;
    }

    free(img_data);
    return EXIT_SUCCESS;
}