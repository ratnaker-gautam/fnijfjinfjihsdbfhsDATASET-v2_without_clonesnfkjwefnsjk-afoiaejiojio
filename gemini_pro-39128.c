//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A struct to hold the memory usage information
typedef struct {
    size_t total;        // Total memory usage in bytes
    size_t resident;     // Resident memory usage in bytes
    size_t shared;       // Shared memory usage in bytes
    size_t text;         // Text segment size in bytes
    size_t data;         // Data segment size in bytes
    size_t stack;        // Stack segment size in bytes
} memory_usage_t;

// Get the current memory usage information
void get_memory_usage(memory_usage_t *usage) {
    // Open the /proc/self/status file
    FILE *fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    // Read the file line by line
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Parse the line
        char *key = strtok(line, ":");
        char *value = strtok(NULL, "\n");
        if (key == NULL || value == NULL) {
            continue;
        }

        // Update the memory usage struct
        if (strcmp(key, "VmSize") == 0) {
            usage->total = strtol(value, NULL, 10);
        } else if (strcmp(key, "VmRSS") == 0) {
            usage->resident = strtol(value, NULL, 10);
        } else if (strcmp(key, "VmData") == 0) {
            usage->data = strtol(value, NULL, 10);
        } else if (strcmp(key, "VmStk") == 0) {
            usage->stack = strtol(value, NULL, 10);
        } else if (strcmp(key, "VmExe") == 0) {
            usage->text = strtol(value, NULL, 10);
        } else if (strcmp(key, "VmHWM") == 0) {
            usage->shared = strtol(value, NULL, 10);
        }
    }

    // Close the file
    fclose(fp);
}

// Print the memory usage information
void print_memory_usage(const memory_usage_t *usage) {
    printf("Total memory usage: %zu bytes\n", usage->total);
    printf("Resident memory usage: %zu bytes\n", usage->resident);
    printf("Shared memory usage: %zu bytes\n", usage->shared);
    printf("Text segment size: %zu bytes\n", usage->text);
    printf("Data segment size: %zu bytes\n", usage->data);
    printf("Stack segment size: %zu bytes\n", usage->stack);
}

// The main function
int main(void) {
    // Get the initial memory usage information
    memory_usage_t initial_usage;
    get_memory_usage(&initial_usage);

    // Allocate a large block of memory
    size_t block_size = 100 * 1024 * 1024; // 100 MB
    void *block = malloc(block_size);
    if (block == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    // Get the current memory usage information
    memory_usage_t current_usage;
    get_memory_usage(&current_usage);

    // Print the memory usage information
    printf("Memory usage before allocation:\n");
    print_memory_usage(&initial_usage);
    printf("\nMemory usage after allocation:\n");
    print_memory_usage(&current_usage);

    // Free the memory block
    free(block);

    // Get the final memory usage information
    memory_usage_t final_usage;
    get_memory_usage(&final_usage);

    // Print the memory usage information
    printf("\nMemory usage after deallocation:\n");
    print_memory_usage(&final_usage);

    return EXIT_SUCCESS;
}