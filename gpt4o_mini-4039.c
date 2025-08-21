//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUF 256

void parse_memory_info(char *line, char *key, long *value) {
    char *token = strtok(line, " ");
    if (token) {
        strcpy(key, token);
        token = strtok(NULL, " ");
        if (token) {
            *value = atol(token); // Convert string to long integer
        }
    }
}

void display_memory_usage() {
    FILE *fp;
    char line[MAX_BUF];
    long total_memory = 0, free_memory = 0, available_memory = 0, buffer_memory = 0;
    long cached_memory = 0, swap_total = 0, swap_free = 0;

    if ((fp = fopen("/proc/meminfo", "r")) == NULL) {
        perror("Error opening /proc/meminfo");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), fp)) {
        char key[50];
        long value;

        parse_memory_info(line, key, &value);

        if (strcmp(key, "MemTotal:") == 0) {
            total_memory = value;
        } else if (strcmp(key, "MemFree:") == 0) {
            free_memory = value;
        } else if (strcmp(key, "MemAvailable:") == 0) {
            available_memory = value;
        } else if (strcmp(key, "Buffers:") == 0) {
            buffer_memory = value;
        } else if (strcmp(key, "Cached:") == 0) {
            cached_memory = value;
        } else if (strcmp(key, "SwapTotal:") == 0) {
            swap_total = value;
        } else if (strcmp(key, "SwapFree:") == 0) {
            swap_free = value;
        }
    }

    fclose(fp);

    printf("Memory Usage Statistics:\n");
    printf("=========================\n");
    printf("Total Memory:          %ld kB\n", total_memory);
    printf("Free Memory:           %ld kB\n", free_memory);
    printf("Available Memory:      %ld kB\n", available_memory);
    printf("Buffers:               %ld kB\n", buffer_memory);
    printf("Cached:                %ld kB\n", cached_memory);
    printf("Total Swap:            %ld kB\n", swap_total);
    printf("Free Swap:             %ld kB\n", swap_free);
    printf("=========================\n");

    long used_memory = total_memory - free_memory;
    printf("Used Memory:           %ld kB\n", used_memory);
    printf("Memory Usage Percentage: %.2f%%\n", ((double)used_memory / total_memory) * 100);
}

int main() {
    display_memory_usage();
    return 0;
}