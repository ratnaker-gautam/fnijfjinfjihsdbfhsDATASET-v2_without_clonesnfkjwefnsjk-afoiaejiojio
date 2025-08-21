//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BOOT_OPTIONS 10
#define MAX_OPTION_LENGTH 50

typedef struct {
    char name[MAX_OPTION_LENGTH];
    int priority;
    int enabled;
} BootOption;

void printBootOptions(BootOption *options, int count) {
    printf("\nCurrent Boot Options:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s [Priority: %d] [%s]\n", 
               i + 1, options[i].name, options[i].priority, 
               options[i].enabled ? "Enabled" : "Disabled");
    }
}

void optimizeBootOptions(BootOption *options, int *count) {
    printf("\nOptimizing Boot Options...\n");
    for (int i = 0; i < *count; i++) {
        // Enable high priority options and disable low priority
        if (options[i].priority > 5 && !options[i].enabled) {
            options[i].enabled = 1;
            printf("Enabled %s\n", options[i].name);
        } else if (options[i].priority <= 5 && options[i].enabled) {
            options[i].enabled = 0;
            printf("Disabled %s\n", options[i].name);
        }
    }
}

void displaySummary(BootOption *options, int count) {
    printf("\nBoot Optimization Summary:\n");
    int enabledCount = 0, disabledCount = 0;
    for (int i = 0; i < count; i++) {
        if (options[i].enabled) {
            enabledCount++;
        } else {
            disabledCount++;
        }
    }
    printf("Enabled Options: %d\n", enabledCount);
    printf("Disabled Options: %d\n", disabledCount);
}

int main() {
    BootOption bootOptions[MAX_BOOT_OPTIONS];
    int optionCount = 7;

    // Initializing some boot options
    strcpy(bootOptions[0].name, "Fast Boot");
    bootOptions[0].priority = 8;
    bootOptions[0].enabled = 0;

    strcpy(bootOptions[1].name, "Security Check");
    bootOptions[1].priority = 5;
    bootOptions[1].enabled = 1;

    strcpy(bootOptions[2].name, "Debug Mode");
    bootOptions[2].priority = 3;
    bootOptions[2].enabled = 1;

    strcpy(bootOptions[3].name, "Graphic Enhancements");
    bootOptions[3].priority = 6;
    bootOptions[3].enabled = 0;

    strcpy(bootOptions[4].name, "Network Boot");
    bootOptions[4].priority = 2;
    bootOptions[4].enabled = 1;

    strcpy(bootOptions[5].name, "Power Saving");
    bootOptions[5].priority = 4;
    bootOptions[5].enabled = 0;

    strcpy(bootOptions[6].name, "Quick Diagnostics");
    bootOptions[6].priority = 7;
    bootOptions[6].enabled = 0;

    printf("Welcome to the Boot Optimizer!\n");
    sleep(1);  // Simulate delay for user experience

    printBootOptions(bootOptions, optionCount);
    optimizeBootOptions(bootOptions, &optionCount);
    displaySummary(bootOptions, optionCount);

    return 0;
}