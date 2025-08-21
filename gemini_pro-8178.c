//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MB (1024 * 1024)

int main() {
    // Get total physical memory
    uint64_t total_mem = 0;
    FILE *fp = fopen("/proc/meminfo", "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "MemTotal:", 9) == 0) {
            total_mem = strtol(line + 9, NULL, 10);
            break;
        }
    }
    fclose(fp);

    // Allocate memory
    uint64_t *buffer = malloc(MB);
    if (buffer == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }
    memset(buffer, 0, MB);

    // Get resident set size
    uint64_t rss = 0;
    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "VmRSS:", 6) == 0) {
            rss = strtol(line + 6, NULL, 10) * 1024;
            break;
        }
    }
    fclose(fp);

    // Print memory usage
    printf("Total physical memory: %llu MB\n", total_mem / MB);
    printf("Resident set size: %llu MB\n", rss / MB);

    // Free memory
    free(buffer);

    return EXIT_SUCCESS;
}