//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define NUM_THREADS 4

typedef struct {
    const char *filename;
    long start;
    long end;
    unsigned long checksum;
} ChecksumTask;

unsigned long calculate_partial_checksum(const char *filename, long start, long end) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return 0;
    }
    
    fseek(file, start, SEEK_SET);
    
    unsigned long checksum = 0;
    char buffer[BUFFER_SIZE];
    size_t bytesRead;

    while (ftell(file) < end && (bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            checksum += buffer[i];
        }
    }

    fclose(file);
    return checksum;
}

void *checksum_worker(void *arg) {
    ChecksumTask *task = (ChecksumTask *)arg;
    task->checksum = calculate_partial_checksum(task->filename, task->start, task->end);
    return NULL;
}

unsigned long finalize_checksum(ChecksumTask tasks[], int num_tasks) {
    unsigned long total_checksum = 0;
    for (int i = 0; i < num_tasks; i++) {
        total_checksum += tasks[i].checksum;
    }
    return total_checksum;
}

void print_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s <filename>\n", prog_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    fseek(file, 0, SEEK_END);
    long filesize = ftell(file);
    fclose(file);

    pthread_t threads[NUM_THREADS];
    ChecksumTask tasks[NUM_THREADS];
    long segment_size = filesize / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        tasks[i].filename = filename;
        tasks[i].start = i * segment_size;
        tasks[i].end = (i == NUM_THREADS - 1) ? filesize : (i + 1) * segment_size;
        tasks[i].checksum = 0;

        if (pthread_create(&threads[i], NULL, checksum_worker, &tasks[i]) != 0) {
            perror("Failed to create thread");
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    unsigned long total_checksum = finalize_checksum(tasks, NUM_THREADS);
    printf("Checksum of file '%s': %lu\n", filename, total_checksum);

    return EXIT_SUCCESS;
}