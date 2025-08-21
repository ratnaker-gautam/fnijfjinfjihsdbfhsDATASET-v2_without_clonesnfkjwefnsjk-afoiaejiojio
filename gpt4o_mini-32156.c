//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Function to read memory statistics from /proc/meminfo
void read_memory_stats() {
    FILE *file = fopen("/proc/meminfo", "r");
    if (!file) {
        perror("Failed to open /proc/meminfo");
        exit(EXIT_FAILURE);
    }
    
    char line[256];
    printf("🌈 Memory Usage Statistics 🌈\n");
    printf("====================================\n");
    
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "MemTotal") || strstr(line, "MemFree") || strstr(line, "Buffers") || strstr(line, "Cached")) {
            printf("%s", line);
        }
    }
    
    fclose(file);
}

// Function to calculate used memory
void calculate_used_memory() {
    FILE *file = fopen("/proc/meminfo", "r");
    if (!file) {
        perror("Failed to open /proc/meminfo");
        exit(EXIT_FAILURE);
    }
    
    unsigned long mem_total = 0;
    unsigned long mem_free = 0;
    unsigned long buffers = 0;
    unsigned long cached = 0;

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "MemTotal")) {
            sscanf(line, "MemTotal: %lu kB", &mem_total);
        } else if (strstr(line, "MemFree")) {
            sscanf(line, "MemFree: %lu kB", &mem_free);
        } else if (strstr(line, "Buffers")) {
            sscanf(line, "Buffers: %lu kB", &buffers);
        } else if (strstr(line, "Cached")) {
            sscanf(line, "Cached: %lu kB", &cached);
        }
    }
    
    fclose(file);
    
    unsigned long used_memory = mem_total - mem_free - buffers - cached;
    printf("📊 Used Memory: %lu kB\n", used_memory);
    
    // Display percentage of used memory
    double percentage_used = ((double)used_memory / (double)mem_total) * 100.0;
    printf("😄 Used Memory Percentage: %.2f%%\n", percentage_used);
}

int main() {
    printf("🎉 Welcome to the Happy RAM Usage Monitor! 🎉\n");
    
    while (1) {
        read_memory_stats();
        calculate_used_memory();
        
        printf("\n💤 Checking again in 5 seconds... (Press Ctrl+C to quit)\n");
        sleep(5); // Sleeps for 5 seconds
    }
    
    return 0;
}