//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SIZE 1024

// Function to get memory usage stats from /proc/meminfo
void get_memory_usage(unsigned long *total, unsigned long *free, unsigned long *available) {
    FILE *file = fopen("/proc/meminfo", "r");
    if (file == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    char line[SIZE];
    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "MemTotal: %lu kB", total) == 1) {
            continue;
        } else if (sscanf(line, "MemFree: %lu kB", free) == 1) {
            continue;
        } else if (sscanf(line, "MemAvailable: %lu kB", available) == 1) {
            continue;
        }
    }
    fclose(file);
}

// Function to display memory usage
void display_memory_usage() {
    unsigned long total_memory = 0;
    unsigned long free_memory = 0;
    unsigned long available_memory = 0;

    get_memory_usage(&total_memory, &free_memory, &available_memory);

    printf("\nMemory Usage Statistics:\n");
    printf("--------------------------\n");
    printf("Total Memory:     %lu kB\n", total_memory);
    printf("Free Memory:      %lu kB\n", free_memory);
    printf("Available Memory: %lu kB\n", available_memory);
    printf("--------------------------\n");

    unsigned long used_memory = total_memory - free_memory;

    printf("Used Memory:      %lu kB\n", used_memory);
    printf("Memory Usage:     %.2f%%\n", (double)used_memory / total_memory * 100);
    printf("--------------------------\n");
}

// Function to simulate a memory consuming task
void memory_hog(int size_in_mb) {
    size_t size = size_in_mb * 1024 * 1024; // Convert MB to bytes
    char *buffer = (char *)malloc(size);
    
    if (buffer == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    
    // Use the allocated memory
    memset(buffer, 1, size);
    printf("Allocated %d MB of memory.\n", size_in_mb);
    
    // Simulate some processing delay
    sleep(1);

    // Free the memory
    free(buffer);
    printf("Freed %d MB of memory.\n", size_in_mb);
}

int main() {
    int memory_hog_size = 100; // Size in MB to allocate for testing
    char command[SIZE];

    while (1) {
        display_memory_usage();
        printf("Press Enter to allocate %d MB of memory (or type 'exit' to quit): ", memory_hog_size);
        if (fgets(command, SIZE, stdin)) {
            command[strcspn(command, "\n")] = 0; // Remove trailing newline
            if (strcmp(command, "exit") == 0) {
                break;
            }
            memory_hog(memory_hog_size);
        }
    }

    printf("Exiting memory usage monitor.\n");
    return 0;
}