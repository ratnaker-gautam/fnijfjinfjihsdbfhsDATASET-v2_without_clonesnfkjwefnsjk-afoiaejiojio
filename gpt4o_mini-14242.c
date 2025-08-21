//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 256
#define GRAPH_HEIGHT 10

void display_memory_status(long total, long free, long available, long used) {
    system("clear"); // Clear the terminal
    printf("Memory Usage Monitor\n");
    printf("=====================\n");
    printf("Total RAM: %ld kB\n", total);
    printf("Free RAM: %ld kB\n", free);
    printf("Available RAM: %ld kB\n", available);
    printf("Used RAM: %ld kB\n", used);
    
    long percent_used = (used * 100) / total;
    long graph_height = (percent_used * GRAPH_HEIGHT) / 100;

    printf("RAM Usage Graph: [");
    for (int i = 0; i < GRAPH_HEIGHT; i++) {
        if (i < graph_height) {
            printf("#");
        } else {
            printf(" ");
        }
    }
    printf("] %ld%% Used\n", percent_used);

    printf("\nPress Ctrl+C to exit...\n");
}

long get_memory_value(const char *key) {
    FILE *file = fopen("/proc/meminfo", "r");
    if (!file) {
        perror("Could not open /proc/meminfo");
        return -1;
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), file)) {
        if (strncmp(buffer, key, strlen(key)) == 0) {
            long value = strtol(buffer + strlen(key), NULL, 10);
            fclose(file);
            return value;
        }
    }

    fclose(file);
    return -1; // Return -1 in case the key was not found
}

int main() {
    while (1) {
        long total = get_memory_value("MemTotal:");
        long free = get_memory_value("MemFree:");
        long available = get_memory_value("MemAvailable:");
        long buffers = get_memory_value("Buffers:");
        long cached = get_memory_value("Cached:");

        if (total == -1 || free == -1 || available == -1 || buffers == -1 || cached == -1) {
            fprintf(stderr, "Failed to retrieve memory information.\n");
            exit(EXIT_FAILURE);
        }

        long used = total - free - buffers - cached; // Calculate used memory

        display_memory_status(total, free, available, used);

        sleep(1); // Update every second
    }

    return 0;
}