//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 256
#define MEMORY_INFO_FILE "/proc/meminfo"

void display_memory_info() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    size_t total_memory = 0, free_memory = 0, available_memory = 0;

    file = fopen(MEMORY_INFO_FILE, "r");
    if (file == NULL) {
        perror("Could not open memory info file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "MemTotal:", 9) == 0) {
            sscanf(line + 9, "%zu", &total_memory);
        } else if (strncmp(line, "MemFree:", 8) == 0) {
            sscanf(line + 8, "%zu", &free_memory);
        } else if (strncmp(line, "MemAvailable:", 13) == 0) {
            sscanf(line + 13, "%zu", &available_memory);
        }
        
        if (total_memory && free_memory && available_memory) {
            break; // Stop reading after we have gathered all necessary data 
        }
    }

    fclose(file);

    printf("Memory Usage Information:\n");
    printf("-------------------------\n");
    printf("Total Memory: %zu kB\n", total_memory);
    printf("Free Memory: %zu kB\n", free_memory);
    printf("Available Memory: %zu kB\n", available_memory);
    printf("\n");

    size_t used_memory = total_memory - free_memory;
    printf("Used Memory: %zu kB (%.2f%%)\n", used_memory, (double)used_memory / total_memory * 100);
}

void monitor_memory_usage() {
    while (1) {
        display_memory_info();
        sleep(5); // Refresh every 5 seconds
    }
}

int main() {
    printf("Starting RAM Usage Monitor...\n");
    monitor_memory_usage();
    return 0;
}