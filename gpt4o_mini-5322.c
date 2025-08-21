//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_BOOTS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int boot_time; // in milliseconds
} BootEntry;

typedef struct {
    BootEntry entries[MAX_BOOTS];
    int count;
} BootList;

void addBootEntry(BootList *bootList, const char *name, int boot_time) {
    if (bootList->count < MAX_BOOTS) {
        BootEntry newEntry;
        snprintf(newEntry.name, MAX_NAME_LENGTH, "%s", name);
        newEntry.boot_time = boot_time;
        bootList->entries[bootList->count] = newEntry;
        bootList->count++;
        printf("Added Boot Entry: %s with Boot Time: %d ms\n", name, boot_time);
    } else {
        printf("Boot List is full! Can't add %s\n", name);
    }
}

void displayBootList(BootList *bootList) {
    printf("\nCurrent Boot List:\n");
    for (int i = 0; i < bootList->count; i++) {
        printf("Boot Entry %d: %s -> %d ms\n", i + 1, bootList->entries[i].name, bootList->entries[i].boot_time);
    }
}

void optimizeBootList(BootList *bootList) {
    for (int i = 0; i < bootList->count - 1; i++) {
        for (int j = 0; j < bootList->count - i - 1; j++) {
            if (bootList->entries[j].boot_time > bootList->entries[j + 1].boot_time) {
                BootEntry temp = bootList->entries[j];
                bootList->entries[j] = bootList->entries[j + 1];
                bootList->entries[j + 1] = temp;
            }
        }
    }
    printf("\nBoot List Optimized!\n");
}

void simulateBootProcess(BootList *bootList) {
    printf("\nStarting boot process...\n");
    for (int i = 0; i < bootList->count; i++) {
        printf("Booting %s...\n", bootList->entries[i].name);
        usleep(bootList->entries[i].boot_time * 1000);
        printf("%s Booted Successfully!\n", bootList->entries[i].name);
    }
}

int main() {
    BootList bootList;
    bootList.count = 0;

    printf("Welcome to the Ultimate Boot Optimizer!\n");
    printf("Let's add some boot entries!\n");

    addBootEntry(&bootList, "Operating System A", 500);
    addBootEntry(&bootList, "Operating System B", 300);
    addBootEntry(&bootList, "Application 1", 700);
    addBootEntry(&bootList, "Utility Tool", 250);
    addBootEntry(&bootList, "Game Launcher", 600);

    displayBootList(&bootList);

    printf("\nOptimizing Boot List...\n");
    optimizeBootList(&bootList);
    displayBootList(&bootList);

    simulateBootProcess(&bootList);

    printf("\nAll boot entries have been processed! Thank you for using the Ultimate Boot Optimizer!\n");
    return 0;
}