//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>

#define MAX_BOOT_OPTIONS 10
#define MAX_OPTION_LENGTH 50

typedef struct {
    char name[MAX_OPTION_LENGTH];
    int priority;
} BootOption;

BootOption bootOptions[MAX_BOOT_OPTIONS];
int optionCount = 0;

void displayBootOptions() {
    printf("Available Boot Options:\n");
    for (int i = 0; i < optionCount; i++) {
        printf("%d: %s (Priority: %d)\n", i + 1, bootOptions[i].name, bootOptions[i].priority);
    }
}

void addBootOption(const char *name, int priority) {
    if (optionCount < MAX_BOOT_OPTIONS) {
        strncpy(bootOptions[optionCount].name, name, MAX_OPTION_LENGTH);
        bootOptions[optionCount].priority = priority;
        optionCount++;
        printf("Boot option '%s' added with priority %d.\n", name, priority);
    } else {
        printf("Maximum boot options limit reached.\n");
    }
}

void sortBootOptions() {
    for (int i = 0; i < optionCount - 1; i++) {
        for (int j = i + 1; j < optionCount; j++) {
            if (bootOptions[i].priority < bootOptions[j].priority) {
                BootOption temp = bootOptions[i];
                bootOptions[i] = bootOptions[j];
                bootOptions[j] = temp;
            }
        }
    }
}

void bootOptionChosen(int index) {
    if (index < 1 || index > optionCount) {
        printf("Invalid option chosen. Please select a valid option.\n");
        return;
    }
    printf("Booting from option: %s...\n", bootOptions[index - 1].name);
    // Simulate booting process
    sleep(2);
    printf("Successfully booted from %s!\n", bootOptions[index - 1].name);
}

int main() {
    char input[100];
    int choice;

    // Adding sample boot options
    addBootOption("Linux Kernel", 5);
    addBootOption("Safe Mode", 3);
    addBootOption("Recovery Mode", 2);
    addBootOption("Windows 10", 4);
    addBootOption("Diagnostic Mode", 1);

    // Main program loop
    while (true) {
        sortBootOptions();
        displayBootOptions();
        
        printf("Choose a boot option (1-%d) or 0 to exit: ", optionCount);
        fgets(input, sizeof(input), stdin);
        choice = atoi(input);

        if (choice == 0) {
            printf("Exiting boot optimizer. Goodbye!\n");
            break;
        }

        bootOptionChosen(choice);
        printf("\n");
    }

    return 0;
}