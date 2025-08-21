//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 4

typedef struct {
    char *image_data;
    int image_size;
    char *watermark_data;
    int watermark_size;
    int start_byte;
    int end_byte;
    int thread_id;
} watermark_thread_args;

void *watermark_thread(void *args) {
    watermark_thread_args *thread_args = (watermark_thread_args *)args;

    // Embed the watermark into the image data.
    for (int i = thread_args->start_byte; i < thread_args->end_byte; i++) {
        thread_args->image_data[i] = thread_args->image_data[i] & ~0x01;
        thread_args->image_data[i] = thread_args->image_data[i] | ((thread_args->watermark_data[i / 8] >> (i % 8)) & 0x01);
    }

    // Free the thread arguments.
    free(thread_args);

    return NULL;
}

int main(int argc, char **argv) {
    // Check if the user has provided the correct number of arguments.
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <image_file> <watermark_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Read the image data from the file.
    FILE *image_file = fopen(argv[1], "rb");
    if (image_file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }
    fseek(image_file, 0, SEEK_END);
    int image_size = ftell(image_file);
    rewind(image_file);
    char *image_data = malloc(image_size);
    if (image_data == NULL) {
        perror("malloc");
        fclose(image_file);
        return EXIT_FAILURE;
    }
    fread(image_data, image_size, 1, image_file);
    fclose(image_file);

    // Read the watermark data from the file.
    FILE *watermark_file = fopen(argv[2], "rb");
    if (watermark_file == NULL) {
        perror("fopen");
        free(image_data);
        return EXIT_FAILURE;
    }
    fseek(watermark_file, 0, SEEK_END);
    int watermark_size = ftell(watermark_file);
    rewind(watermark_file);
    char *watermark_data = malloc(watermark_size);
    if (watermark_data == NULL) {
        perror("malloc");
        fclose(watermark_file);
        free(image_data);
        return EXIT_FAILURE;
    }
    fread(watermark_data, watermark_size, 1, watermark_file);
    fclose(watermark_file);

    // Create the thread arguments.
    watermark_thread_args thread_args[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_args[i].image_data = image_data;
        thread_args[i].image_size = image_size;
        thread_args[i].watermark_data = watermark_data;
        thread_args[i].watermark_size = watermark_size;
        thread_args[i].start_byte = i * (image_size / MAX_THREADS);
        thread_args[i].end_byte = (i + 1) * (image_size / MAX_THREADS);
        thread_args[i].thread_id = i;
    }

    // Create the threads.
    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, watermark_thread, &thread_args[i]) != 0) {
            perror("pthread_create");
            free(image_data);
            free(watermark_data);
            for (int j = 0; j < i; j++) {
                pthread_join(threads[j], NULL);
            }
            return EXIT_FAILURE;
        }
    }

    // Wait for the threads to finish.
    for (int i = 0; i < MAX_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            free(image_data);
            free(watermark_data);
            return EXIT_FAILURE;
        }
    }

    // Write the watermarked image data to the file.
    FILE *output_file = fopen(argv[3], "wb");
    if (output_file == NULL) {
        perror("fopen");
        free(image_data);
        free(watermark_data);
        return EXIT_FAILURE;
    }
    fwrite(image_data, image_size, 1, output_file);
    fclose(output_file);

    // Free the memory.
    free(image_data);
    free(watermark_data);

    return EXIT_SUCCESS;
}