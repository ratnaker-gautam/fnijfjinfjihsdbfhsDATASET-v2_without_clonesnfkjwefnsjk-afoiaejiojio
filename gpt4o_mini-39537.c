//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

typedef struct {
    FILE *file;
    long start;
    long end;
    unsigned long *checksum;
} ThreadData;

unsigned long compute_checksum(char *buffer, size_t size) {
    unsigned long checksum = 0;
    for (size_t i = 0; i < size; i++) {
        checksum += buffer[i];
    }
    return checksum;
}

void *calculate_checksum(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    char *buffer = malloc(BUFFER_SIZE);
    if (!buffer) {
        perror("Failed to allocate memory");
        pthread_exit(NULL);
    }

    fseek(data->file, data->start, SEEK_SET);
    
    size_t read_size = 0;
    unsigned long partial_checksum = 0;

    while (data->start < data->end && (read_size = fread(buffer, 1, BUFFER_SIZE, data->file)) > 0) {
        partial_checksum += compute_checksum(buffer, read_size);
        data->start += read_size;
    }

    *data->checksum = partial_checksum;
    free(buffer);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    const int num_threads = 4;
    pthread_t threads[num_threads];
    ThreadData thread_data[num_threads];
    unsigned long checksums[num_threads];
    
    long chunk_size = file_size / num_threads;

    for (int i = 0; i < num_threads; i++) {
        thread_data[i].file = file;
        thread_data[i].start = i * chunk_size;
        thread_data[i].end = (i == num_threads - 1) ? file_size : (i + 1) * chunk_size;
        thread_data[i].checksum = &checksums[i];

        if (pthread_create(&threads[i], NULL, calculate_checksum, &thread_data[i]) != 0) {
            perror("Failed to create thread");
            fclose(file);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to complete
    unsigned long total_checksum = 0;
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
        total_checksum += checksums[i];
    }

    fclose(file);

    printf("The checksum of the file '%s' is: %lu\n", argv[1], total_checksum);
    return EXIT_SUCCESS;
}