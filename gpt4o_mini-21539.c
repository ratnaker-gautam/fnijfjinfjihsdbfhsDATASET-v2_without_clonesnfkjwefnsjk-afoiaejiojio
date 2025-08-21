//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 100

void generate_mandelbrot(int *image) {
    double min_re = -2.0, max_re = 2.0;
    double min_im = -2.0, max_im = 2.0;
    double re_factor = (max_re - min_re) / (WIDTH - 1);
    double im_factor = (max_im - min_im) / (HEIGHT - 1);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_re = min_re + x * re_factor;
            double c_im = max_im - y * im_factor;
            double z_re = c_re, z_im = c_im;
            int i;

            for (i = 0; i < MAX_ITER; i++) {
                if (z_re * z_re + z_im * z_im > 4.0) break;
                double new_re = z_re * z_re - z_im * z_im + c_re;
                double new_im = 2 * z_re * z_im + c_im;
                z_re = new_re;
                z_im = new_im;
            }

            int color = (i == MAX_ITER) ? 0 : (i % 256);
            image[y * WIDTH + x] = color;
        }
    }
}

void save_image(const char *filename, int *image) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        perror("Error opening file for writing");
        exit(1);
    }

    fprintf(f, "P5\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, sizeof(int), WIDTH * HEIGHT, f);
    fclose(f);
}

void display_image(const char *filename) {
    char command[100];
    sprintf(command, "display %s", filename); // For Linux display
    system(command);
}

int main() {
    int *image = malloc(WIDTH * HEIGHT * sizeof(int));
    if (!image) {
        perror("Failed to allocate memory");
        return 1;
    }

    printf("Generating the Mandelbrot set...\n");
    generate_mandelbrot(image);

    const char *filename = "mandelbrot.pgm";
    save_image(filename, image);
    printf("Image saved as %s\n", filename);

    display_image(filename);

    free(image);
    return 0;
}