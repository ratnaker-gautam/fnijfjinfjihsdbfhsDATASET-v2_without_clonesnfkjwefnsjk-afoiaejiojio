//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 256

typedef struct MemoryInfo {
    long totalMemory;
    long freeMemory;
    long availableMemory;
    long usedMemory;
} MemoryInfo;

void getMemoryInfo(MemoryInfo *memInfo) {
    FILE *fp;
    char buffer[BUFFER_SIZE];

    fp = fopen("/proc/meminfo", "r");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
        if (strstr(buffer, "MemTotal:") != NULL) {
            sscanf(buffer, "MemTotal: %ld kB", &(memInfo->totalMemory));
        } else if (strstr(buffer, "MemFree:") != NULL) {
            sscanf(buffer, "MemFree: %ld kB", &(memInfo->freeMemory));
        } else if (strstr(buffer, "MemAvailable:") != NULL) {
            sscanf(buffer, "MemAvailable: %ld kB", &(memInfo->availableMemory));
        }
    }

    memInfo->usedMemory = memInfo->totalMemory - memInfo->freeMemory;

    fclose(fp);
}

void displayMemoryInfo(MemoryInfo *memInfo) {
    system("clear");
    printf("Memory Usage Monitor\n");
    printf("---------------------\n");
    printf("Total Memory:      %ld kB\n", memInfo->totalMemory);
    printf("Free Memory:       %ld kB\n", memInfo->freeMemory);
    printf("Used Memory:       %ld kB\n", memInfo->usedMemory);
    printf("Available Memory:  %ld kB\n", memInfo->availableMemory);
    printf("\nPress Ctrl+C to exit.\n");
}

int main() {
    MemoryInfo memInfo;

    while (1) {
        getMemoryInfo(&memInfo);
        displayMemoryInfo(&memInfo);
        sleep(1); // Update every second
    }

    return 0;
}