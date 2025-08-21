//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define BUFFER_SIZE 256

typedef struct {
    float total_memory;
    float free_memory;
    float used_memory;
} MemoryStats;

MemoryStats mem_stats;
pthread_mutex_t lock;

void* monitor_memory(void* arg) {
    while (1) {
        FILE* file = fopen("/proc/meminfo", "r");
        if (!file) {
            perror("Error opening /proc/meminfo");
            pthread_exit(NULL);
        }

        char buffer[BUFFER_SIZE];
        float total = 0, free = 0;

        while (fgets(buffer, BUFFER_SIZE, file)) {
            if (sscanf(buffer, "MemTotal: %f kB", &total) == 1) {
                total /= 1024; // Convert to MB
            }
            if (sscanf(buffer, "MemFree: %f kB", &free) == 1) {
                free /= 1024; // Convert to MB
            }
        }
        fclose(file);

        pthread_mutex_lock(&lock);
        mem_stats.total_memory = total;
        mem_stats.free_memory = free;
        mem_stats.used_memory = total - free;
        pthread_mutex_unlock(&lock);

        sleep(1); // Update every second
    }
    return NULL;
}

void display_memory_stats() {
    while (1) {
        pthread_mutex_lock(&lock);
        printf("\rTotal Memory: %.2f MB | Free Memory: %.2f MB | Used Memory: %.2f MB  ", 
                mem_stats.total_memory, mem_stats.free_memory, mem_stats.used_memory);
        fflush(stdout);
        pthread_mutex_unlock(&lock);
        usleep(500000); // Update display every half-second
    }
}

int main() {
    pthread_t monitor_thread;
    pthread_mutex_init(&lock, NULL);
    
    if (pthread_create(&monitor_thread, NULL, monitor_memory, NULL) != 0) {
        fprintf(stderr, "Error creating monitor thread\n");
        return EXIT_FAILURE;
    }
    
    display_memory_stats();
    
    pthread_join(monitor_thread, NULL);
    pthread_mutex_destroy(&lock);
    
    return EXIT_SUCCESS;
}