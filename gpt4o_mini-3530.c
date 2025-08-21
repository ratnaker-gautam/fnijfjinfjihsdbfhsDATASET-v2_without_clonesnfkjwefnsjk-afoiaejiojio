//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_BOOT_ENTRIES 10
#define MAX_PATH_LENGTH 256
#define MAX_LABEL_LENGTH 64

typedef struct {
    char label[MAX_LABEL_LENGTH];
    char command[MAX_PATH_LENGTH];
    int priority; // Lower numbers indicate higher priority
} BootEntry;

typedef struct {
    BootEntry entries[MAX_BOOT_ENTRIES];
    int count;
} BootManager;

void initialize_boot_manager(BootManager *bm) {
    bm->count = 0;
}

int add_boot_entry(BootManager *bm, const char *label, const char *command, int priority) {
    if (bm->count >= MAX_BOOT_ENTRIES) {
        printf("Error: Maximum boot entries reached.\n");
        return -1;
    }
    strncpy(bm->entries[bm->count].label, label, MAX_LABEL_LENGTH);
    strncpy(bm->entries[bm->count].command, command, MAX_PATH_LENGTH);
    bm->entries[bm->count].priority = priority;
    bm->count++;
    return 0;
}

void sort_boot_entries(BootManager *bm) {
    for (int i = 0; i < bm->count - 1; i++) {
        for (int j = i + 1; j < bm->count; j++) {
            if (bm->entries[i].priority > bm->entries[j].priority) {
                BootEntry temp = bm->entries[i];
                bm->entries[i] = bm->entries[j];
                bm->entries[j] = temp;
            }
        }
    }
}

void display_boot_entries(const BootManager *bm) {
    printf("\nBoot Entries:\n");
    for (int i = 0; i < bm->count; i++) {
        printf("[%d] %s - %s (Priority: %d)\n", 
               i + 1, bm->entries[i].label, bm->entries[i].command, bm->entries[i].priority);
    }
}

void execute_boot_entry(const BootEntry *entry) {
    printf("Executing: %s\n", entry->command);
    int ret = system(entry->command);
    if (ret == -1) {
        perror("System call failed");
    }
}

int main() {
    BootManager boot_manager;
    initialize_boot_manager(&boot_manager);

    add_boot_entry(&boot_manager, "Ubuntu", "/usr/bin/ubuntu", 1);
    add_boot_entry(&boot_manager, "Windows", "/usr/bin/windows", 2);
    add_boot_entry(&boot_manager, "Fedora", "/usr/bin/fedora", 3);
    add_boot_entry(&boot_manager, "Arch Linux", "/usr/bin/arch", 4);

    sort_boot_entries(&boot_manager);
    display_boot_entries(&boot_manager);

    int choice;
    printf("\nSelect the number of the boot entry you want to execute: ");
    scanf("%d", &choice);
    
    if (choice < 1 || choice > boot_manager.count) {
        printf("Invalid choice.\n");
        return 1;
    }

    execute_boot_entry(&boot_manager.entries[choice - 1]);

    return 0;
}