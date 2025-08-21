//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/sysinfo.h>

void displayHeader() {
    printf("=====[ RAM Usage Monitor: A Scribe's Ledger ]=====\n");
    printf("|      Track yon system's memory with great care   |\n");
    printf("===================================================\n");
}

void displayMemoryInfo(struct sysinfo *info) {
    long totalRam = info->totalram / (1024 * 1024);  // Convert to MB
    long freeRam = info->freeram / (1024 * 1024);    // Convert to MB
    long usedRam = totalRam - freeRam;                // Calculate used RAM

    printf("| Total RAM: %ld MB\n", totalRam);
    printf("| Free RAM: %ld MB\n", freeRam);
    printf("| Used RAM: %ld MB\n", usedRam);
    printf("===================================================\n");
}

void displayMemoryStatus(struct sysinfo *info) {
    printf("Herein lies the state of the realm's memory:\n\n");
    displayMemoryInfo(info);
}

int main() {
    struct sysinfo info;
    int refreshRate = 5; // Set to refresh every 5 seconds

    displayHeader();
    
    while (1) {
        // Gather the kingdom's memory statistics
        if (sysinfo(&info) != 0) {
            fprintf(stderr, "Alas! Could not retrieve the memory status.\n");
            return EXIT_FAILURE;
        }

        // Display the status of the realm's resources
        displayMemoryStatus(&info);

        // Pause for a spell
        printf("Rest thy eyes for %d seconds...\n", refreshRate);
        sleep(refreshRate);
    }

    return EXIT_SUCCESS;
}