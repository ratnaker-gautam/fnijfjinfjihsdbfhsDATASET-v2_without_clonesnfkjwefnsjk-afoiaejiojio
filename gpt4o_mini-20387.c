//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_BOOT_OPTIONS 10
#define MAX_OPTION_LENGTH 50

typedef struct BootOption {
    char name[MAX_OPTION_LENGTH];
    int priority;
} BootOption;

typedef struct BootManager {
    BootOption options[MAX_BOOT_OPTIONS];
    int count;
} BootManager;

void initializeBootManager(BootManager *bm) {
    bm->count = 0;
}

void addBootOption(BootManager *bm, const char *name, int priority) {
    if (bm->count < MAX_BOOT_OPTIONS) {
        strncpy(bm->options[bm->count].name, name, MAX_OPTION_LENGTH);
        bm->options[bm->count].priority = priority;
        bm->count++;
    } else {
        printf("Boot option cannot be added. Maximum limit reached.\n");
    }
}

void sortBootOptions(BootManager *bm) {
    for (int i = 0; i < bm->count - 1; i++) {
        for (int j = i + 1; j < bm->count; j++) {
            if (bm->options[i].priority < bm->options[j].priority) {
                BootOption temp = bm->options[i];
                bm->options[i] = bm->options[j];
                bm->options[j] = temp;
            }
        }
    }
}

void displayBootOptions(BootManager *bm) {
    printf("\nAvailable Boot Options:\n");
    for (int i = 0; i < bm->count; i++) {
        printf("Option %d: %s (Priority: %d)\n", i + 1, bm->options[i].name, bm->options[i].priority);
    }
}

void executeBootOption(const char *option) {
    printf("Booting into %s...\n", option);
    // Simulate the booting process with a sleep
    sleep(2);
    printf("%s booted successfully!\n", option);
}

int main() {
    BootManager bootManager;
    initializeBootManager(&bootManager);

    // Sample boot options.
    addBootOption(&bootManager, "Linux Kernel", 10);
    addBootOption(&bootManager, "Windows Boot Manager", 5);
    addBootOption(&bootManager, "Recovery Mode", 3);
    addBootOption(&bootManager, "Advanced Options", 7);
    addBootOption(&bootManager, "Boot from USB", 4);

    sortBootOptions(&bootManager);
    displayBootOptions(&bootManager);

    int choice;
    printf("\nSelect the number of the boot option to execute: ");
    scanf("%d", &choice);

    if (choice > 0 && choice <= bootManager.count) {
        executeBootOption(bootManager.options[choice - 1].name);
    } else {
        printf("Invalid selection. Please run the program again.\n");
    }

    return 0;
}