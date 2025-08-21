//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

void display_memory_info() {
    FILE *file = fopen("/proc/meminfo", "r");
    if (file == NULL) {
        perror("Could not open /proc/meminfo");
        return;
    }

    char line[256];
    long total_memory = 0, free_memory = 0, available_memory = 0;

    // Read memory information line by line
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "MemTotal:", 8) == 0) {
            sscanf(line + 9, "%ld", &total_memory);
        } else if (strncmp(line, "MemFree:", 8) == 0) {
            sscanf(line + 9, "%ld", &free_memory);
        } else if (strncmp(line, "MemAvailable:", 13) == 0) {
            sscanf(line + 14, "%ld", &available_memory);
        }
    }

    fclose(file);

    // Present the memory usage in a whimsical style
    printf("🌌 🪐🌠 Current Cosmic RAM Usage 🌠🪐 🌌\n");
    printf("------------------------------------------------\n");
    printf("✨ Total Memory:      %ld kB \n", total_memory);
    printf("✨ Free Memory:       %ld kB \n", free_memory);
    printf("✨ Available Memory:   %ld kB \n", available_memory);
    printf("✨ Used Memory:       %ld kB \n", total_memory - free_memory);
    printf("------------------------------------------------\n");
}

void countdown(int seconds) {
    for (int i = seconds; i > 0; i--) {
        printf("🔭 Next update in %d seconds... 🌌\n", i);
        sleep(1);
    }
    printf("🚀 Updating Memory Stats! 🚀\n");
}

int main() {
    printf("🌌 Welcome to the Cosmic RAM Usage Monitor 🌌\n");
    
    while (1) {
        display_memory_info();
        countdown(5); // Countdown for 5 seconds
    }

    return 0;
}