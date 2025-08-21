//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 256
#define DELAY_SECONDS 2

void display_memory_info() {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    char *labels[] = {"MemTotal:", "MemFree:", "MemAvailable:", "Buffers:", "Cached:"};
    long values[5];  // Stores the memory values to be printed later
    int index;

    // Open the meminfo file
    fp = fopen("/proc/meminfo", "r");
    if (fp == NULL) {
        perror("Failed to open /proc/meminfo");
        return;
    }
    
    // Read the memory info and store in values array
    while (fgets(buffer, BUFFER_SIZE, fp)) {
        for (index = 0; index < 5; index++) {
            if (strstr(buffer, labels[index])) {
                sscanf(buffer, "%*s %ld", &values[index]);
            }
        }
    }
    
    fclose(fp);

    // Displaying memory in a creative way
    printf("\n==================== 💾 MEMORY USAGE MONITOR 💾 ====================\n");
    printf("Total Memory: \t\t\t%ld kB\n", values[0]);
    printf("Free Memory: \t\t\t%ld kB\n", values[1]);
    printf("Available Memory: \t\t%ld kB\n", values[2]);
    printf("Buffers: \t\t\t%ld kB\n", values[3]);
    printf("Cached: \t\t\t%ld kB\n", values[4]);
    printf("==================================================================\n");
}

int main() {
    printf("Welcome to the Memory Usage Monitor!\n");
    printf("Monitoring RAM usage every %d seconds...\n", DELAY_SECONDS);

    while (1) {
        display_memory_info();
        sleep(DELAY_SECONDS);
    }

    return 0;
}