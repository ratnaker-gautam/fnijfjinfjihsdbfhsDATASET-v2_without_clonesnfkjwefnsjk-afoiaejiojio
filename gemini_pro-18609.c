//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <pthread.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    int start_x, end_x;
    int start_y, end_y;
    double re_min, re_max;
    double im_min, im_max;
    int max_iter;
    int *image;
} fractal_data;

void *fractal_thread(void *data) {
    fractal_data *f = (fractal_data *)data;

    for (int x = f->start_x; x < f->end_x; x++) {
        for (int y = f->start_y; y < f->end_y; y++) {
            double re = f->re_min + (f->re_max - f->re_min) * x / WIDTH;
            double im = f->im_min + (f->im_max - f->im_min) * y / HEIGHT;

            double z_re = re;
            double z_im = im;
            int iter = 0;

            while (iter < f->max_iter && z_re * z_re + z_im * z_im < 4.0) {
                double temp = z_re * z_re - z_im * z_im + re;
                z_im = 2.0 * z_re * z_im + im;
                z_re = temp;
                iter++;
            }

            f->image[x + y * WIDTH] = iter;
        }
    }

    return NULL;
}

int main() {
    int num_threads = 4;
    pthread_t threads[num_threads];
    fractal_data data[num_threads];

    int image[WIDTH * HEIGHT];

    double re_min = -2.0;
    double re_max = 1.0;
    double im_min = -1.5;
    double im_max = 1.5;
    int max_iter = 256;

    for (int i = 0; i < num_threads; i++) {
        data[i].start_x = i * WIDTH / num_threads;
        data[i].end_x = (i + 1) * WIDTH / num_threads;
        data[i].start_y = 0;
        data[i].end_y = HEIGHT;
        data[i].re_min = re_min;
        data[i].re_max = re_max;
        data[i].im_min = im_min;
        data[i].im_max = im_max;
        data[i].max_iter = max_iter;
        data[i].image = image;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, fractal_thread, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int iter = image[x + y * WIDTH];
            unsigned char color = iter * 255 / max_iter;
            fprintf(fp, "%d %d %d ", color, color, color);
        }
    }

    fclose(fp);

    return 0;
}