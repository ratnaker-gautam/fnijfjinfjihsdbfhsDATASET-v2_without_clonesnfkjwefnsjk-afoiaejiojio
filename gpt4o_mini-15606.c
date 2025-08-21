//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOT_ENTRIES 10
#define ENTRY_LEN 50

typedef struct {
    char name[ENTRY_LEN];
    int priority;
} BootEntry;

void initializeBootEntries(BootEntry entries[], int count);
void displayBootEntries(BootEntry entries[], int count);
void optimizeBootOrder(BootEntry entries[], int count);
int compare(const void *a, const void *b);

int main() {
    BootEntry bootEntries[MAX_BOOT_ENTRIES];
    int entryCount = 5;

    printf("Boot Order Optimizer\n");
    printf("=====================\n");

    // Initialize boot entries with some example values
    initializeBootEntries(bootEntries, entryCount);

    // Display initial boot entries
    printf("Initial Boot Order:\n");
    displayBootEntries(bootEntries, entryCount);

    // Optimize the boot order
    optimizeBootOrder(bootEntries, entryCount);

    // Display optimized boot entries
    printf("\nOptimized Boot Order:\n");
    displayBootEntries(bootEntries, entryCount);

    return 0;
}

void initializeBootEntries(BootEntry entries[], int count) {
    strcpy(entries[0].name, "Hard Disk");
    entries[0].priority = 1;

    strcpy(entries[1].name, "USB Drive");
    entries[1].priority = 3;

    strcpy(entries[2].name, "CD/DVD Drive");
    entries[2].priority = 4;

    strcpy(entries[3].name, "Network Boot");
    entries[3].priority = 2;

    strcpy(entries[4].name, "Floppy Drive");
    entries[4].priority = 5;
}

void displayBootEntries(BootEntry entries[], int count) {
    for (int i = 0; i < count; i++) {
        printf(" %s (Priority: %d)\n", entries[i].name, entries[i].priority);
    }
}

void optimizeBootOrder(BootEntry entries[], int count) {
    qsort(entries, count, sizeof(BootEntry), compare);
}

int compare(const void *a, const void *b) {
    BootEntry *entryA = (BootEntry *)a;
    BootEntry *entryB = (BootEntry *)b;

    return entryA->priority - entryB->priority;
}