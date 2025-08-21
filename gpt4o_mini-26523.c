//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void display_memory_usage(int total_memory, int free_memory) {
    int used_memory = total_memory - free_memory;
    int percentage_used = (used_memory * 100) / total_memory;

    printf("\n🎉 Memory Usage Monitor 🎉\n");
    printf("-------------------------------\n");
    printf("Total Memory: %d kB\n", total_memory);
    printf("Free Memory: %d kB\n", free_memory);
    printf("Used Memory: %d kB\n", used_memory);
    printf("Usage Percentage: %d%%\n", percentage_used);
    printf("-------------------------------\n\n");
}

void get_memory_info(int *total_memory, int *free_memory) {
    FILE *file = fopen("/proc/meminfo", "r");
    if (file == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "MemTotal:")) {
            sscanf(line, "MemTotal: %d kB", total_memory);
        } else if (strstr(line, "MemFree:")) {
            sscanf(line, "MemFree: %d kB", free_memory);
        }

        // Break early if we have found both values
        if (*total_memory > 0 && *free_memory > 0) {
            break;
        }
    }

    fclose(file);
}

int main() {
    printf("🌈 Welcome to the Happy RAM Usage Monitor! 🌈\n");
    printf("Let's see how much memory you're using right now! 😊\n\n");

    int total_memory = 0;
    int free_memory = 0;

    while (1) {
        get_memory_info(&total_memory, &free_memory);
        display_memory_usage(total_memory, free_memory);

        printf("Updating in 5 seconds...\n");
        sleep(5);
    }

    return 0;
}