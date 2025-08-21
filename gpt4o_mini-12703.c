//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MEM_INFO_PATH "/proc/meminfo"
#define SLEEP_INTERVAL 2

// Function Prototypes
void display_memory_usage();
void parse_meminfo(char *line, const char *key, long *value);
void show_usage(const long total, const long free, const long buffers, const long cached);

int main() {
    printf("-----------------------------------------------------\n");
    printf("         Welcome to the Imaginative RAM Monitor!\n");
    printf("-----------------------------------------------------\n");

    while (1) {
        display_memory_usage();
        sleep(SLEEP_INTERVAL); // Sleep for a defined interval
    }
    
    return 0; // This will never be reached in the infinite loop
}

void display_memory_usage() {
    FILE *file = fopen(MEM_INFO_PATH, "r");
    if (!file) {
        perror("Failed to open /proc/meminfo");
        exit(EXIT_FAILURE);
    }

    long total_memory = 0, free_memory = 0, buffers = 0, cached = 0;
    char line[256];

    // Read and parse the memory information from /proc/meminfo
    while (fgets(line, sizeof(line), file)) {
        parse_meminfo(line, "MemTotal:", &total_memory);
        parse_meminfo(line, "MemFree:", &free_memory);
        parse_meminfo(line, "Buffers:", &buffers);
        parse_meminfo(line, "Cached:", &cached);
    }

    fclose(file);

    // Show memory usage
    show_usage(total_memory, free_memory, buffers, cached);
}

void parse_meminfo(char *line, const char *key, long *value) {
    if (strncmp(line, key, strlen(key)) == 0) {
        sscanf(line + strlen(key), "%ld", value);
    }
}

void show_usage(const long total, const long free, const long buffers, const long cached) {
    long used = total - free - buffers - cached;
    long available = free + buffers + cached;

    // Display memory usage percentage for each component
    printf("-----------------------------------------------------\n");
    printf("Total Memory:     %ld kB\n", total);
    printf("Used Memory:      %ld kB (%.2f%%)\n", used, (double)used / total * 100);
    printf("Free Memory:      %ld kB (%.2f%%)\n", free, (double)free / total * 100);
    printf("Buffers:          %ld kB\n", buffers);
    printf("Cached:           %ld kB\n", cached);
    printf("------------------------------------------\n");
    printf("Available Memory:  %ld kB (%.2f%%)\n", available, (double)available / total * 100);
    printf("-----------------------------------------------------\n");
}