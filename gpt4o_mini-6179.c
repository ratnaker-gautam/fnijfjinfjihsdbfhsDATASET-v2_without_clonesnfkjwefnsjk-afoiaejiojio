//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_THREADS 5
#define REFRESH_INTERVAL 5

void* monitor_memory(void* threadid) {
    long tid = (long)threadid;
    while (1) {
        FILE *file = fopen("/proc/meminfo", "r");
        if (file == NULL) {
            fprintf(stderr, "Error opening /proc/meminfo\n");
            pthread_exit(NULL);
        }

        char line[256];
        long total_memory = 0, free_memory = 0;

        while (fgets(line, sizeof(line), file)) {
            if (sscanf(line, "MemTotal: %ld kB", &total_memory) == 1) {
                // Found total memory
            }
            if (sscanf(line, "MemFree: %ld kB", &free_memory) == 1) {
                // Found free memory
            }
        }
        fclose(file);

        // Calculate used memory
        long used_memory = total_memory - free_memory;
        printf("Thread %ld: Total Memory = %ld kB, Used Memory = %ld kB, Free Memory = %ld kB\n",
               tid, total_memory, used_memory, free_memory);
        
        sleep(REFRESH_INTERVAL);
    }
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    pthread_t threads[NUM_THREADS];
    int rc;
    long t;

    for (t = 0; t < NUM_THREADS; t++) {
        printf("Creating thread %ld\n", t);
        rc = pthread_create(&threads[t], NULL, monitor_memory, (void *)t);
        if (rc) {
            fprintf(stderr, "Error: unable to create thread %ld, %d\n", t, rc);
            exit(-1);
        }
    }

    // Let the main thread wait for a certain period before exiting to keep threads running.
    sleep(30); // Main thread sleeps for 30 seconds

    // Optionally, cancel the threads to clean up.
    for (t = 0; t < NUM_THREADS; t++) {
        pthread_cancel(threads[t]);
        pthread_join(threads[t], NULL);
    }

    printf("Main thread finished.\n");
    pthread_exit(NULL);
}