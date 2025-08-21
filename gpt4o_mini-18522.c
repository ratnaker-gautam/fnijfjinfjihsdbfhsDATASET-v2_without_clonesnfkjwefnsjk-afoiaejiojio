//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 255

typedef struct {
    int start_x;
    int end_x;
    unsigned char *image;
} thread_data;

void save_image(const unsigned char *image, const char *filename) {
    FILE *f = fopen(filename, "wb");
    fprintf(f, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, sizeof(unsigned char), WIDTH * HEIGHT * 3, f);
    fclose(f);
}

void *calculate_fractal(void *arg) {
    thread_data *data = (thread_data *)arg;
    int start_x = data->start_x;
    int end_x = data->end_x;
    
    for (int x = start_x; x < end_x; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double zx = 3.0 * (x - WIDTH / 2) / (WIDTH / 2);
            double zy = 2.0 * (y - HEIGHT / 2) / (HEIGHT / 2);
            int iter = 0;

            while (zx * zx + zy * zy < 4 && iter < MAX_ITER) {
                double tmp = zx * zx - zy * zy + 0.355;
                zy = 2.0 * zx * zy + 0.355;
                zx = tmp;
                iter++;
            }

            unsigned char color = (unsigned char)(iter * (255 / MAX_ITER));
            int pixel_index = (x + y * WIDTH) * 3;
            data->image[pixel_index] = color;        // R
            data->image[pixel_index + 1] = 0;        // G
            data->image[pixel_index + 2] = 255 - color; // B
        }
    }
    return NULL;
}

int main() {
    unsigned char *image = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        fprintf(stderr, "Could not allocate image buffer.\n");
        return 1;
    }

    pthread_t threads[4];
    thread_data thread_args[4];
    
    for (int i = 0; i < 4; i++) {
        thread_args[i].start_x = i * (WIDTH / 4);
        thread_args[i].end_x = (i + 1) * (WIDTH / 4);
        thread_args[i].image = image;
        pthread_create(&threads[i], NULL, calculate_fractal, &thread_args[i]);
    }

    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    save_image(image, "fractal.ppm");
    free(image);

    printf("Fractal image generated: fractal.ppm\n");
    return 0;
}