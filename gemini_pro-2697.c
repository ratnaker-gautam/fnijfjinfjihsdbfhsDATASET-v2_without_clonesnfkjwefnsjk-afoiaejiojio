//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <pthread.h>

#define WIDTH 1024
#define HEIGHT 1024

typedef struct {
    double xmin, xmax, ymin, ymax;
    int max_iter;
    int *image;
} fractal_args;

void *generate_fractal(void *args) {
    fractal_args *f = (fractal_args *)args;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_re = f->xmin + (f->xmax - f->xmin) * x / WIDTH;
            double c_im = f->ymin + (f->ymax - f->ymin) * y / HEIGHT;

            double z_re = 0, z_im = 0;
            int iter = 0;

            while (iter < f->max_iter && z_re * z_re + z_im * z_im < 4) {
                double tmp = z_re * z_re - z_im * z_im + c_re;
                z_im = 2 * z_re * z_im + c_im;
                z_re = tmp;

                iter++;
            }

            f->image[y * WIDTH + x] = iter;
        }
    }

    return NULL;
}

int main() {
    fractal_args f = {
        .xmin = -2.0,
        .xmax = 1.0,
        .ymin = -1.5,
        .ymax = 1.5,
        .max_iter = 1000,
        .image = malloc(WIDTH * HEIGHT * sizeof(int))
    };

    pthread_t threads[8];

    for (int i = 0; i < 8; i++) {
        pthread_create(&threads[i], NULL, generate_fractal, &f);
    }

    for (int i = 0; i < 8; i++) {
        pthread_join(threads[i], NULL);
    }

    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int iter = f.image[y * WIDTH + x];
            double hue = (double)iter / f.max_iter;
            int r = (int)(255 * (1 - hue));
            int g = (int)(255 * hue);
            int b = 0;

            fprintf(fp, "%d %d %d ", r, g, b);
        }

        fprintf(fp, "\n");
    }

    fclose(fp);

    free(f.image);

    return 0;
}