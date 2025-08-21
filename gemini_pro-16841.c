//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/time.h>

// Define the RAM usage structure
typedef struct ram_usage {
    long long total;
    long long resident;
    long long share;
} ram_usage;

// Get the current RAM usage
ram_usage get_ram_usage(void) {
    struct rusage usage;

    // Get the resource usage
    getrusage(RUSAGE_SELF, &usage);

    // Return the RAM usage
    ram_usage ram;
    ram.total = usage.ru_maxrss;
    ram.resident = usage.ru_minflt;
    ram.share = usage.ru_ixrss;
    return ram;
}

// Print the RAM usage
void print_ram_usage(ram_usage ram) {
    printf("Total RAM usage: %lld bytes\n", ram.total);
    printf("Resident RAM usage: %lld bytes\n", ram.resident);
    printf("Shared RAM usage: %lld bytes\n", ram.share);
}

// Main function
int main(void) {
    // Get the initial RAM usage
    ram_usage initial = get_ram_usage();

    // Allocate some memory
    char *buffer = malloc(1024 * 1024 * 10);

    // Get the current RAM usage
    ram_usage current = get_ram_usage();

    // Print the RAM usage
    printf("Initial RAM usage:\n");
    print_ram_usage(initial);

    printf("Current RAM usage:\n");
    print_ram_usage(current);

    // Free the memory
    free(buffer);

    // Get the final RAM usage
    ram_usage final = get_ram_usage();

    // Print the RAM usage
    printf("Final RAM usage:\n");
    print_ram_usage(final);

    return 0;
}