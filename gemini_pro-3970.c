//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <limits.h>
#include <pthread.h>

#define MANDEL_MAX_ITER 1000
#define WIDTH 800
#define HEIGHT 600

typedef unsigned char byte;

struct thread_data {
    int start;
    int end;
    byte *image;
};

void *mandelbrot(void *arg) {
    struct thread_data *data = arg;

    for (int y = data->start; y < data->end; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double cx = 2.0 * (x - WIDTH / 2) / (0.5 * WIDTH);
            double cy = 2.0 * (y - HEIGHT / 2) / (0.5 * HEIGHT);
            double zx = cx, zy = cy;
            int iter = 0;

            while (iter < MANDEL_MAX_ITER && zx * zx + zy * zy < 4.0) {
                double tmp = zx * zx - zy * zy + cx;
                zy = 2.0 * zx * zy + cy;
                zx = tmp;
                iter++;
            }

            data->image[y * WIDTH + x] = iter == MANDEL_MAX_ITER ? 0 : (byte) iter;
        }
    }

    return NULL;
}

int main() {
    byte *image = calloc(WIDTH * HEIGHT, sizeof(byte));
    if (!image) {
        perror("calloc");
        return EXIT_FAILURE;
    }

    pthread_t threads[4];

    struct thread_data data[4] = {
        {0, HEIGHT / 4, image},
        {HEIGHT / 4, HEIGHT / 2, image},
        {HEIGHT / 2, 3 * HEIGHT / 4, image},
        {3 * HEIGHT / 4, HEIGHT, image}
    };

    for (int i = 0; i < 4; i++) {
        if (pthread_create(&threads[i], NULL, mandelbrot, &data[i])) {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < 4; i++) {
        if (pthread_join(threads[i], NULL)) {
            perror("pthread_join");
            return EXIT_FAILURE;
        }
    }

    FILE *fp = fopen("mandelbrot.pgm", "w");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    fprintf(fp, "P2\n%d %d\n%d\n", WIDTH, HEIGHT, UCHAR_MAX);
    fwrite(image, WIDTH * HEIGHT, sizeof(byte), fp);
    fclose(fp);

    free(image);
    return EXIT_SUCCESS;
}