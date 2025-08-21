//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOT_OPTIONS 10
#define OPTION_LENGTH 50

typedef struct {
    char name[OPTION_LENGTH];
    int priority;
    int disabled;
} BootOption;

void initializeBootOptions(BootOption options[], int *count) {
    strcpy(options[0].name, "Fast Startup");
    options[0].priority = 1;
    options[0].disabled = 0;

    strcpy(options[1].name, "Memory Test");
    options[1].priority = 2;
    options[1].disabled = 0;

    strcpy(options[2].name, "Network Boot");
    options[2].priority = 3;
    options[2].disabled = 0;

    strcpy(options[3].name, "USB Boot");
    options[3].priority = 4;
    options[3].disabled = 0;

    strcpy(options[4].name, "Graphics Driver Initialization");
    options[4].priority = 5;
    options[4].disabled = 0;

    *count = 5;
}

void displayBootOptions(BootOption options[], int count) {
    printf("Current Boot Options:\n");
    for (int i = 0; i < count; i++) {
        if (options[i].disabled) {
            printf(" [DISABLED] %s (Priority: %d)\n", options[i].name, options[i].priority);
        } else {
            printf(" [ENABLED] %s (Priority: %d)\n", options[i].name, options[i].priority);
        }
    }
}

void optimizeBootOptions(BootOption options[], int count) {
    char userChoice[OPTION_LENGTH];
    printf("Which option would you like to disable for faster booting? (Enter the exact name)\n");
    scanf(" %[^\n]%*c", userChoice);

    for (int i = 0; i < count; i++) {
        if (strcmp(options[i].name, userChoice) == 0 && !options[i].disabled) {
            options[i].disabled = 1;
            printf("Option '%s' has been disabled. This should optimize your boot time!\n", options[i].name);
            return;
        }
    }

    printf("Option '%s' not found or is already disabled. Please check the name and try again.\n", userChoice);
}

void inquireFurtherOptimizations() {
    char response[10];
    printf("Would you like to know about other optimization techniques? (yes/no)\n");
    scanf(" %[^\n]%*c", response);
    if (strcmp(response, "yes") == 0) {
        printf("Consider disabling unused hardware features in your BIOS!\n");
        printf("Adjust your operating system settings for startup applications!\n");
    } else {
        printf("Alright! Enjoy a faster boot time!\n");
    }
}

int main() {
    BootOption bootOptions[MAX_BOOT_OPTIONS];
    int count = 0;

    initializeBootOptions(bootOptions, &count);

    printf("Welcome to the Boot Optimizer! Let's explore your boot options...\n");
    displayBootOptions(bootOptions, count);

    printf("Are you ready to optimize your boot process? (yes/no)\n");
    char ready[10];
    scanf(" %[^\n]%*c", ready);
    
    if (strcmp(ready, "yes") == 0) {
        optimizeBootOptions(bootOptions, count);
    } else {
        printf("No worries, you can come back anytime to optimize your boot options!\n");
        return 0;
    }

    displayBootOptions(bootOptions, count);
    inquireFurtherOptimizations();

    printf("Thank you for using the Boot Optimizer! Your system is now faster on boot.\n");

    return 0;
}