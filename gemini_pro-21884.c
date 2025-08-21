//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/resource.h>

// Get current RAM usage in MB
int get_ram_usage() {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    return usage.ru_maxrss / 1024;
}

// Main function
int main() {
    // Initialize variables
    int i, j, k;
    char *data;

    // Allocate a large chunk of memory
    data = malloc(100 * 1024 * 1024);
    if (data == NULL) {
        printf("Error allocating memory\n");
        return 1;
    }

    // Fill the memory with random data
    for (i = 0; i < 100 * 1024 * 1024; i++) {
        data[i] = rand() % 256;
    }

    // Loop through the data and do some calculations
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 10000; j++) {
            for (k = 0; k < 100; k++) {
                data[i * 10000 * 100 + j * 100 + k] += data[i * 10000 * 100 + j * 100 + k - 1];
            }
        }
    }

    // Get the current RAM usage
    int ram_usage = get_ram_usage();

    // Print the RAM usage
    printf("RAM usage: %d MB\n", ram_usage);

    // Free the allocated memory
    free(data);

    return 0;
}