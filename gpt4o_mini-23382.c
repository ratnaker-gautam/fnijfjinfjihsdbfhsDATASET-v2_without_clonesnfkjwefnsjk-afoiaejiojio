//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

typedef struct {
    int start_row;
    int end_row;
    unsigned char* image_data;
} mandelbrot_args;

void* compute_mandelbrot(void* args) {
    mandelbrot_args* m_args = (mandelbrot_args*)args;
    int start_row = m_args->start_row;
    int end_row = m_args->end_row;
    unsigned char* image_data = m_args->image_data;

    for (int y = start_row; y < end_row; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_re = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double c_im = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            double z_re = c_re, z_im = c_im;
            int is_inside = 1;
            int iter;

            for (iter = 0; iter < MAX_ITER; iter++) {
                double z_re2 = z_re * z_re;
                double z_im2 = z_im * z_im;
                if (z_re2 + z_im2 > 4.0) {
                    is_inside = 0;
                    break;
                }
                z_im = 2.0 * z_re * z_im + c_im;
                z_re = z_re2 - z_im2 + c_re;
            }

            // Color based on the number of iterations
            int color = (is_inside) ? 0 : (iter % 256);
            image_data[(y * WIDTH + x) * 3 + 0] = color; // R
            image_data[(y * WIDTH + x) * 3 + 1] = 0;   // G
            image_data[(y * WIDTH + x) * 3 + 2] = 255 - color; // B
        }
    }
    return NULL;
}

int main() {
    int num_threads = 8;
    pthread_t threads[num_threads];
    mandelbrot_args m_args[num_threads];
    unsigned char* image_data = malloc(WIDTH * HEIGHT * 3);
    if (image_data == NULL) {
        perror("Unable to allocate memory for image data");
        return -1;
    }

    // Create threads
    int rows_per_thread = HEIGHT / num_threads;
    for (int i = 0; i < num_threads; i++) {
        m_args[i].start_row = i * rows_per_thread;
        m_args[i].end_row = (i + 1) * rows_per_thread;
        m_args[i].image_data = image_data;

        // Adjust the last thread to cover any remaining rows
        if (i == num_threads - 1) {
            m_args[i].end_row = HEIGHT; 
        }

        pthread_create(&threads[i], NULL, compute_mandelbrot, (void*)&m_args[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Write the output to a PPM file
    FILE* fp = fopen("mandelbrot.ppm", "wb");
    if (fp == NULL) {
        perror("Unable to open file for writing");
        free(image_data);
        return -1;
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image_data, 3, WIDTH * HEIGHT, fp);
    fclose(fp);
    free(image_data);

    printf("Mandelbrot fractal generated and saved as mandelbrot.ppm\n");
    return 0;
}