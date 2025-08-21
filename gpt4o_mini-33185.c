//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 256

void print_memory_usage(float total, float used, float free, float shared, float buff_cache) {
    printf("Memory Usage:\n");
    printf("Total: %.2f MB\n", total);
    printf("Used: %.2f MB\n", used);
    printf("Free: %.2f MB\n", free);
    printf("Shared: %.2f MB\n", shared);
    printf("Buffer/Cache: %.2f MB\n", buff_cache);
    printf("Percentage Used: %.2f%%\n", (used / total) * 100);
    printf("\n--------------------------------------------------\n");
}

void get_memory_usage() {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    float total, used, free, shared, buff_cache;
    
    // Execute the free command and obtain the output
    fp = popen("free -m", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    // Read the output line by line
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Parse the output to get memory values
        if (strstr(buffer, "Mem:")) {
            sscanf(buffer, "Mem: %f %f %f %f %f", &total, &used, &free, &shared, &buff_cache);
            break;
        }
    }

    // Close the command stream
    pclose(fp);

    // Print the memory usage information
    print_memory_usage(total, used, free, shared, buff_cache);
}

int main() {
    while (1) {
        get_memory_usage();
        sleep(5); // Update every 5 seconds
    }
    return 0;
}