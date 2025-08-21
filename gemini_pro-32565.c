//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold RAM usage information
typedef struct ram_usage {
    size_t total_ram;
    size_t used_ram;
    size_t free_ram;
} ram_usage;

// Function to get RAM usage information
ram_usage* get_ram_usage(void) {
    ram_usage* usage = malloc(sizeof(ram_usage));
    if (!usage) {
        return NULL;
    }

    FILE* meminfo = fopen("/proc/meminfo", "r");
    if (!meminfo) {
        free(usage);
        return NULL;
    }

    char line[256];
    while (fgets(line, sizeof(line), meminfo)) {
        if (strstr(line, "MemTotal:")) {
            sscanf(line, "MemTotal: %lu kB", &usage->total_ram);
        } else if (strstr(line, "MemFree:")) {
            sscanf(line, "MemFree: %lu kB", &usage->free_ram);
        } else if (strstr(line, "MemAvailable:")) {
            sscanf(line, "MemAvailable: %lu kB", &usage->used_ram);
        }
    }

    fclose(meminfo);
    return usage;
}

// Function to print RAM usage information
void print_ram_usage(ram_usage* usage) {
    printf("Total RAM: %lu MB\n", usage->total_ram / 1024);
    printf("Used RAM: %lu MB\n", usage->used_ram / 1024);
    printf("Free RAM: %lu MB\n", usage->free_ram / 1024);
}

int main(void) {
    ram_usage* usage = get_ram_usage();
    if (!usage) {
        printf("Error getting RAM usage information\n");
        return 1;
    }

    print_ram_usage(usage);
    free(usage);
    return 0;
}