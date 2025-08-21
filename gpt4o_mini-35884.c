//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>

#define MAX_MEMORY_SAMPLES 100
#define SAMPLE_INTERVAL 1 // in seconds

typedef struct {
    size_t memory_usage[MAX_MEMORY_SAMPLES];
    int total_samples;
    pthread_mutex_t lock;
} memory_monitor_t;

memory_monitor_t monitor;

void* memory_sampling_thread(void* args) {
    while (monitor.total_samples < MAX_MEMORY_SAMPLES) {
        FILE* file = fopen("/proc/self/statm", "r");
        if (file == NULL) {
            perror("Error opening /proc/self/statm");
            exit(EXIT_FAILURE);
        }
        
        size_t memory_kb;
        fscanf(file, "%*s %lu", &memory_kb); // We focus on the second column (resident set size)
        fclose(file);

        pthread_mutex_lock(&monitor.lock);
        monitor.memory_usage[monitor.total_samples] = memory_kb * 1024; // Convert to bytes
        monitor.total_samples++;
        pthread_mutex_unlock(&monitor.lock);

        sleep(SAMPLE_INTERVAL);
    }
    return NULL;
}

void* memory_display_thread(void* args) {
    while (1) {
        pthread_mutex_lock(&monitor.lock);
        printf("\rMemory Usage (Bytes): ");
        for (int i = 0; i < monitor.total_samples; i++) {
            printf("%lu ", monitor.memory_usage[i]);
        }
        fflush(stdout);
        pthread_mutex_unlock(&monitor.lock);

        sleep(SAMPLE_INTERVAL);
    }
    return NULL;
}

int main() {
    monitor.total_samples = 0;
    pthread_mutex_init(&monitor.lock, NULL);

    pthread_t sampling_thread, display_thread;
    pthread_create(&sampling_thread, NULL, memory_sampling_thread, NULL);
    pthread_create(&display_thread, NULL, memory_display_thread, NULL);

    pthread_join(sampling_thread, NULL);
    printf("\nSampling completed. Total samples taken: %d\n", monitor.total_samples);
    pthread_cancel(display_thread);

    pthread_mutex_destroy(&monitor.lock);
    return 0;
}