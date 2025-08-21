//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <pthread.h>

// Define the maximum number of iterations
#define MAX_ITER 1000

// Define the complex plane size
#define PLANE_SIZE 2.0

// Define the number of threads
#define NUM_THREADS 8

// Define the thread data structure
typedef struct {
    int start;
    int end;
    int width;
    int height;
    double complex *plane;
    int *image;
} thread_data_t;

// Define the thread function
void *thread_func(void *arg) {
    // Get the thread data
    thread_data_t *data = (thread_data_t *)arg;

    // Iterate over the pixels in the assigned range
    for (int y = data->start; y < data->end; y++) {
        for (int x = 0; x < data->width; x++) {
            // Calculate the complex number for the pixel
            double complex c = data->plane[y * data->width + x];

            // Calculate the number of iterations for the pixel
            int iterations = 0;
            double complex z = 0.0;
            while (cabs(z) < 2.0 && iterations < MAX_ITER) {
                z = z * z + c;
                iterations++;
            }

            // Set the pixel color based on the number of iterations
            data->image[y * data->width + x] = iterations;
        }
    }

    // Return NULL to indicate success
    return NULL;
}

// Main function
int main(int argc, char **argv) {
    // Get the image size from the command line
    if (argc != 3) {
        fprintf(stderr, "Usage: %s width height\n", argv[0]);
        return EXIT_FAILURE;
    }
    int width = atoi(argv[1]);
    int height = atoi(argv[2]);

    // Create the complex plane
    double complex *plane = malloc(width * height * sizeof(double complex));
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            plane[y * width + x] = -PLANE_SIZE + (PLANE_SIZE * 2.0 * x / width) + I * (-PLANE_SIZE + (PLANE_SIZE * 2.0 * y / height));
        }
    }

    // Create the image
    int *image = malloc(width * height * sizeof(int));

    // Create the thread pool
    pthread_t threads[NUM_THREADS];

    // Divide the image into NUM_THREADS chunks and create a thread for each chunk
    int chunk_size = height / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data_t *data = malloc(sizeof(thread_data_t));
        data->start = i * chunk_size;
        data->end = (i + 1) * chunk_size;
        data->width = width;
        data->height = height;
        data->plane = plane;
        data->image = image;
        pthread_create(&threads[i], NULL, thread_func, data);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Write the image to a file
    FILE *fp = fopen("fractal.ppm", "wb");
    fprintf(fp, "P3\n%d %d\n255\n", width, height);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            fprintf(fp, "%d %d %d ", image[y * width + x] % 256, image[y * width + x] % 256, image[y * width + x] % 256);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);

    // Free the memory
    free(plane);
    free(image);

    return EXIT_SUCCESS;
}