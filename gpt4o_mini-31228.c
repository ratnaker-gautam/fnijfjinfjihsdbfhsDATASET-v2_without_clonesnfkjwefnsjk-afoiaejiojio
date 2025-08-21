//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/sysinfo.h>

void printMemoryInfo(struct sysinfo *info) {
    printf("Memory Info:\n");
    printf("Total RAM: %lu MB\n", info->totalram / (1024 * 1024));
    printf("Free RAM: %lu MB\n", info->freeram / (1024 * 1024));
    printf("Used RAM: %lu MB\n", (info->totalram - info->freeram) / (1024 * 1024));
    printf("Shared RAM: %lu MB\n", info->sharedram / (1024 * 1024));
    printf("Buffer RAM: %lu MB\n", info->bufferram / (1024 * 1024));
    printf("Total Swap: %lu MB\n", info->totalswap / (1024 * 1024));
    printf("Free Swap: %lu MB\n", info->freeswap / (1024 * 1024));
    printf("\n");
}

int main() {
    struct sysinfo memInfo;
    const int delay = 5; // delay in seconds
    char unit = 'M'; // Memory unit in MegaBytes

    printf("Attention! Welcome to the RAM Usage Monitoring Odyssey!\n");
    printf("Let the data whisper secrets of your machine...\n");

    while (1) {
        // Get system statistics
        if (sysinfo(&memInfo) == -1) {
            perror("sysinfo error");
            return 1;
        }

        // Engage the Memory Info Display
        printMemoryInfo(&memInfo);

        // Suspended animation
        printf("Hush! The numbers are calculating...\n");
        sleep(delay);
        
        // The numeric dance continues...
        for (int i = 0; i < 10; i++) {
            printf("Counting... %d\n", i);
            usleep(500000); // half a second
        }

        // Engage poetic pondering
        printf("Oh, the wondrous ebb and flow of memory!\n");
        printf("In the grand theater of computing...\n");
    }

    return 0;
}