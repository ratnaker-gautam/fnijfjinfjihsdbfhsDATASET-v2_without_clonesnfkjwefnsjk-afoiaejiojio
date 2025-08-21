//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BOOT_OPTIONS 10
#define BOOT_TIMEOUT 5

typedef struct {
    char name[50];
    int priority;
} BootOption;

BootOption bootOptions[MAX_BOOT_OPTIONS];
int bootOptionCount = 0;

void addBootOption(const char *name, int priority) {
    if (bootOptionCount < MAX_BOOT_OPTIONS) {
        strncpy(bootOptions[bootOptionCount].name, name, sizeof(bootOptions[bootOptionCount].name) - 1);
        bootOptions[bootOptionCount].name[sizeof(bootOptions[bootOptionCount].name) - 1] = '\0';
        bootOptions[bootOptionCount].priority = priority;
        bootOptionCount++;
    } else {
        printf("Maximum boot options reached!\n");
    }
}

int compareBootOptions(const void *a, const void *b) {
    return ((BootOption *)b)->priority - ((BootOption *)a)->priority;
}

void displayBootOptions() {
    printf("Available Boot Options:\n");
    for (int i = 0; i < bootOptionCount; i++) {
        printf("  %d. %s (Priority: %d)\n", i + 1, bootOptions[i].name, bootOptions[i].priority);
    }
}

void executeBootOption(int index) {
    if (index >= 0 && index < bootOptionCount) {
        printf("Booting %s...\n", bootOptions[index].name);
        // Simulate booting process
        sleep(2); // Delay to simulate boot time
        printf("%s successfully booted!\n", bootOptions[index].name);
    } else {
        printf("Invalid boot option selected!\n");
    }
}

void startBootProcess() {
    // Sort boot options by priority
    qsort(bootOptions, bootOptionCount, sizeof(BootOption), compareBootOptions);
    
    displayBootOptions();
    
    // Start countdown for the default option or user input
    printf("Press ENTER to boot the top option or select an option in %d seconds...\n", BOOT_TIMEOUT);
    
    // Use a non-blocking approach to wait for user input
    char userInput[10];
    
    for (int timeLeft = BOOT_TIMEOUT; timeLeft > 0; timeLeft--) {
        printf("Booting in %d seconds...\r", timeLeft);
        fflush(stdout);
        usleep(1000000);  // Sleep for 1 second
        
        if (read(STDIN_FILENO, userInput, sizeof(userInput) - 1) > 0) {
            // If user pressed enter, boot the top option
            if (userInput[0] == '\n') {
                executeBootOption(0); // Boot the first option
                return;
            } else {
                // Process user input
                int optionNumber = atoi(userInput);
                if (optionNumber > 0 && optionNumber <= bootOptionCount) {
                    executeBootOption(optionNumber - 1); // Adjust to 0-based index
                    return;
                } else {
                    printf("Invalid input! Booting default...\n");
                    sleep(1);
                    executeBootOption(0);
                    return;
                }
            }
        }
    }
    printf("\nNo input detected. Booting the default option...\n");
    executeBootOption(0);
}

int main() {
    addBootOption("Ubuntu 20.04", 10);
    addBootOption("Memtest86+", 5);
    addBootOption("Windows 10", 3);
    addBootOption("Fedora 34", 4);
    
    startBootProcess();
    
    return 0;
}