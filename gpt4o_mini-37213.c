//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ENTRIES 5
#define NAME_LENGTH 50
#define STATUS_LENGTH 10

typedef struct {
    char name[NAME_LENGTH];
    char status[STATUS_LENGTH];
} BootProcess;

void initializeProcesses(BootProcess processes[]) {
    strcpy(processes[0].name, "Network Service");
    strcpy(processes[0].status, "Enabled");

    strcpy(processes[1].name, "Logging Driver");
    strcpy(processes[1].status, "Enabled");

    strcpy(processes[2].name, "Graphics Driver");
    strcpy(processes[2].status, "Enabled");

    strcpy(processes[3].name, "Audio Driver");
    strcpy(processes[3].status, "Enabled");

    strcpy(processes[4].name, "Backup Service");
    strcpy(processes[4].status, "Enabled");
}

void displayProcesses(BootProcess processes[], int count) {
    printf("\nCurrent Boot Processes:\n");
    for (int i = 0; i < count; i++) {
        printf("%d) %s - %s\n", i + 1, processes[i].name, processes[i].status);
    }
}

void optimizeBootProcesses(BootProcess processes[], int count) {
    int choice;
    char newStatus[STATUS_LENGTH];

    while (1) {
        displayProcesses(processes, count);
        printf("\nSelect a process to toggle (1-%d) or (0 to quit): ", count);
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > count) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        // Toggle the status of the selected process
        if (strcmp(processes[choice - 1].status, "Enabled") == 0) {
            strcpy(processes[choice - 1].status, "Disabled");
        } else {
            strcpy(processes[choice - 1].status, "Enabled");
        }

        printf("%s is now %s.\n", processes[choice - 1].name, processes[choice - 1].status);
    }
}

int main() {
    BootProcess processes[MAX_ENTRIES];
    initializeProcesses(processes);

    printf("Welcome to the Boot Optimizer!\n");
    optimizeBootProcesses(processes, MAX_ENTRIES);

    printf("Optimizations complete. Thank you for using the Boot Optimizer.\n");
    return 0;
}