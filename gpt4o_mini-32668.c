//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

void display_memory_usage() {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    
    // Opening the file containing memory information
    fp = fopen("/proc/meminfo", "r");
    if (fp == NULL) {
        perror("Error opening /proc/meminfo");
        return;
    }
    
    printf("\nMemory Usage Details:\n");
    printf("-------------------------\n");

    // Reading and displaying each line of memory information
    while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
        // Print only relevant lines for better clarity
        if (strstr(buffer, "MemTotal") || strstr(buffer, "MemFree") || 
            strstr(buffer, "MemAvailable") || strstr(buffer, "Buffers") || 
            strstr(buffer, "Cached")) {
            printf("%s", buffer);
        }
    }
    
    fclose(fp);
}

int main() {
    // Informing the user about what this program does
    printf("Welcome to the RAM Usage Monitor!\n");
    printf("This program will introspectively display the current RAM usage on your Linux system.\n");
    printf("Let's dive into the intricacies of your system's memory usage...\n\n");
    
    // Allow the user to see updates at intervals
    while (1) {
        display_memory_usage();
        
        // Time delay before updating the display
        printf("\nUpdating memory usage... (Press Ctrl+C to exit)\n");
        sleep(5); // Wait for 5 seconds before the next update
    }
    
    return 0;
}