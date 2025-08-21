//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <sys/sysinfo.h>

#define NUM_THREADS 5
#define ALLOC_SIZE 50 * 1024 * 1024 // Allocate 50 MB per thread
#define MONITOR_INTERVAL 2 // seconds

void *memory_consumer(void *arg) {
    // Allocate a buffer to consume memory
    char *buffer = malloc(ALLOC_SIZE);
    if (buffer == NULL) {
        perror("Memory allocation failed");
        return NULL;
    }

    // Initialize the buffer to avoid potential compiler optimization
    memset(buffer, 0, ALLOC_SIZE);

    printf("Thread %ld is consuming %d MB of memory\n", (long)arg, ALLOC_SIZE / (1024 * 1024));

    // Pause to retain memory usage
    while (1) {
        sleep(1);
    }

    free(buffer);
    return NULL;
}

void monitor_memory_usage() {
    struct sysinfo info;

    while (1) {
        if (sysinfo(&info) == 0) {
            long total_ram = info.totalram;
            long free_ram = info.freeram;

            printf("Total RAM: %.2f GB, Free RAM: %.2f GB\n", total_ram / (1024.0 * 1024.0 * 1024.0), free_ram / (1024.0 * 1024.0 * 1024.0));
        } else {
            perror("sysinfo failed");
        }
        sleep(MONITOR_INTERVAL);
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;

    // Create memory consumer threads
    for (i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, memory_consumer, (void *)(long)i) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Start monitoring memory usage in the main thread
    monitor_memory_usage();

    // Wait for the threads to finish (which they won't in this example)
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}