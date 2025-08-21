//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_BOOT_ENTRIES 5
#define NAME_LENGTH 30
#define MAX_OPERATIONS 3

typedef struct {
    char name[NAME_LENGTH];
    int bootTime; // in milliseconds
    int priority; // lower number = higher priority
} BootEntry;

BootEntry bootEntries[MAX_BOOT_ENTRIES];

void displayBootEntries() {
    printf("\n--- Current Boot Entries ---\n");
    printf("Name\t\tBoot Time (ms)\tPriority\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < MAX_BOOT_ENTRIES; i++) {
        if (strlen(bootEntries[i].name) > 0) {
            printf("%s\t\t%d\t\t%d\n", bootEntries[i].name, bootEntries[i].bootTime, bootEntries[i].priority);
        }
    }
}

void initBootEntries() {
    strcpy(bootEntries[0].name, "SuperOS");
    bootEntries[0].bootTime = 500;
    bootEntries[0].priority = 1;

    strcpy(bootEntries[1].name, "LunarLinux");
    bootEntries[1].bootTime = 600;
    bootEntries[1].priority = 2;

    strcpy(bootEntries[2].name, "CosmicCore");
    bootEntries[2].bootTime = 700;
    bootEntries[2].priority = 3;

    strcpy(bootEntries[3].name, "QuantumQuick");
    bootEntries[3].bootTime = 400;
    bootEntries[3].priority = 4;

    strcpy(bootEntries[4].name, "GalacticGlimmer");
    bootEntries[4].bootTime = 800;
    bootEntries[4].priority = 5;
}

void optimizeBoot() {
    printf("\n--- Optimizing Boot Procedure ---\n");
    for (int i = 0; i < MAX_BOOT_ENTRIES; i++) {
        if (strlen(bootEntries[i].name) > 0) {
            // Imagine we are compressing the boot time by reducing it based on priority
            int reducedTime = bootEntries[i].bootTime - (bootEntries[i].priority * 10);
            if (reducedTime < 0) {
                reducedTime = 0; // Don't want negative boot times, that would be silly!
            }
            bootEntries[i].bootTime = reducedTime;
            printf("Optimized %s boot time from %d ms to %d ms!\n", bootEntries[i].name, 
                    bootEntries[i].bootTime + (bootEntries[i].priority * 10), bootEntries[i].bootTime);
        }
    }
}

void shuffleBootEntries() {
    printf("\n--- Shuffling Boot Entries to a New Order ---\n");
    for (int i = 0; i < MAX_BOOT_ENTRIES; i++) {
        int randomIndex = rand() % MAX_BOOT_ENTRIES;
        BootEntry temp = bootEntries[i];
        bootEntries[i] = bootEntries[randomIndex];
        bootEntries[randomIndex] = temp;
    }
}

void printOptimizedResults() {
    printf("\n--- Final Boot Metrics ---\n");
    displayBootEntries();
    
    int totalBootTime = 0;
    for (int i = 0; i < MAX_BOOT_ENTRIES; i++) {
        totalBootTime += bootEntries[i].bootTime;
    }
    printf("\nTotal Optimized Boot Time: %d ms\n", totalBootTime);
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    initBootEntries(); // Initialize the boot entries
    displayBootEntries(); // Display the original entries

    optimizeBoot(); // Optimize the boot times
    shuffleBootEntries(); // Shuffle the boot entries for fun
    printOptimizedResults(); // Print the optimized results

    return 0;
}