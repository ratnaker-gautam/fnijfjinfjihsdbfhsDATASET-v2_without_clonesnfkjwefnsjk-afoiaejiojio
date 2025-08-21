//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_SIZE 1024
#define NUM_THREADS 4

typedef struct {
    char *data;
    int start;
    int end;
    unsigned long checksum;
} ThreadData;

unsigned long calculate_checksum(const char *data, int start, int end) {
    unsigned long checksum = 0;
    for (int i = start; i < end; i++) {
        checksum += (unsigned char)data[i];
    }
    return checksum;
}

void *thread_function(void *arg) {
    ThreadData *tdata = (ThreadData *)arg;
    tdata->checksum = calculate_checksum(tdata->data, tdata->start, tdata->end);
    pthread_exit(NULL);
}

int main() {
    FILE *file;
    long file_length;
    char *data;
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    unsigned long total_checksum = 0;

    // Sample input file
    const char *filename = "input.txt";

    // Open the file
    file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return EXIT_FAILURE;
    }

    // Determine the file length
    fseek(file, 0, SEEK_END);
    file_length = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Allocate memory for file data
    data = (char *)malloc(file_length);
    if (data == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        fclose(file);
        return EXIT_FAILURE;
    }

    // Read file data into memory
    fread(data, 1, file_length, file);
    fclose(file);

    // Divide the workload among threads
    int chunk_size = file_length / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].data = data;
        thread_data[i].start = i * chunk_size;
        thread_data[i].end = (i == NUM_THREADS - 1) ? file_length : (i + 1) * chunk_size;

        // Create thread
        if (pthread_create(&threads[i], NULL, thread_function, &thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            free(data);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to complete and calculate total checksum
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_checksum += thread_data[i].checksum;
    }

    // Print the final checksum
    printf("Checksum: %lu\n", total_checksum);

    // Cleanup
    free(data);
    return EXIT_SUCCESS;
}