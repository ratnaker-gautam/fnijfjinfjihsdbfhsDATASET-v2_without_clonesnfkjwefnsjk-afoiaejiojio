//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define BUFFER_SIZE 256

// Function to read memory information from /proc/meminfo
void read_meminfo(char *buffer, size_t size) {
    FILE *fp = fopen("/proc/meminfo", "r");
    if (!fp) {
        perror("Failed to open /proc/meminfo");
        exit(EXIT_FAILURE);
    }

    size_t bytesRead = fread(buffer, sizeof(char), size, fp);
    if (bytesRead > 0) {
        buffer[bytesRead] = '\0';  // Null-terminate the string
    }

    fclose(fp);
}

// Function to parse memory information and extract total and free memory
void parse_meminfo(const char *buffer, long *total, long *free) {
    char line[BUFFER_SIZE];
    *total = 0;
    *free = 0;
    
    const char *total_prefix = "MemTotal:";
    const char *free_prefix = "MemFree:";

    // Use strtok to split the buffer into lines
    char *token = strtok(buffer, "\n");
    while (token) {
        if (strncmp(token, total_prefix, strlen(total_prefix)) == 0) {
            sscanf(token + strlen(total_prefix), "%ld", total);
        } else if (strncmp(token, free_prefix, strlen(free_prefix)) == 0) {
            sscanf(token + strlen(free_prefix), "%ld", free);
        }
        token = strtok(NULL, "\n");
    }
}

// Function to display memory usage
void display_memory_usage(long total, long free) {
    long used = total - free;
    double usage_percentage = ((double) used / total) * 100.0;

    printf("Total Memory: %ld kB\n", total);
    printf("Free Memory: %ld kB\n", free);
    printf("Used Memory: %ld kB (%.2f%%)\n", used, usage_percentage);
    printf("---------------------------------\n");
}

// Function to monitor memory usage
void monitor_memory_usage() {
    char buffer[BUFFER_SIZE * 10]; // Buffer to store /proc/meminfo data
    long total_memory, free_memory;
    
    while (1) {
        read_meminfo(buffer, sizeof(buffer));
        parse_meminfo(buffer, &total_memory, &free_memory);
        display_memory_usage(total_memory, free_memory);
        
        sleep(5); // Wait for 5 seconds before the next check
    }
}

// Main function
int main() {
    printf("RAM Usage Monitor - Running...\n");
    printf("Press Ctrl+C to stop the monitor.\n");
    monitor_memory_usage();
    
    return 0;
}