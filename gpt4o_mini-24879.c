//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_BOOT_OPTIONS 5
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int execution_time; // In milliseconds
} BootOption;

// Function declarations
void displayBootOptions(BootOption options[], int count);
void optimizeBoot(BootOption options[], int count);
void bootUp(BootOption options[], int count);

int main() {
    BootOption bootOptions[MAX_BOOT_OPTIONS] = {
        {"Loading Kernel", 500},
        {"Initializing Hardware", 700},
        {"Starting Services", 1200},
        {"Mounting Filesystems", 300},
        {"Launching GUI", 1500}
    };

    printf("Welcome to the Lively Boot Optimizer!\n");
    printf("Let's speed up your boot process with a few tweaks!\n");
    
    sleep(1); // Simulated delay for effect

    displayBootOptions(bootOptions, MAX_BOOT_OPTIONS);
    
    optimizeBoot(bootOptions, MAX_BOOT_OPTIONS);
    
    bootUp(bootOptions, MAX_BOOT_OPTIONS);
    
    printf("Your system is ready to rock and roll! Enjoy your day!\n");

    return 0;
}

void displayBootOptions(BootOption options[], int count) {
    printf("\nCurrent Boot Options:\n");
    for (int i = 0; i < count; i++) {
        printf("  [%d] %s - Takes %d ms\n", i + 1, options[i].name, options[i].execution_time);
    }
    printf("\n");
}

void optimizeBoot(BootOption options[], int count) {
    printf("Optimizing... Hang tight!\n");
    sleep(2); // Simulated optimization delay

    // Simple optimization: Reduce time for certain options
    options[0].execution_time *= 0.9; // Load kernel faster
    options[1].execution_time *= 0.8; // Init hardware faster
    options[2].execution_time *= 0.85; // Start services faster

    printf("Optimization Complete!\n");
    displayBootOptions(options, count);
}

void bootUp(BootOption options[], int count) {
    printf("\nStarting the Boot Process in a Lively Manner:\n\n");
    
    // Randomly shuffle the order of boot options to add some excitement
    srand(time(NULL));
    for (int i = 0; i < count; i++) {
        int j = rand() % count;
        BootOption temp = options[i];
        options[i] = options[j];
        options[j] = temp;
    }

    for (int i = 0; i < count; i++) {
        printf("🚀 Booting: %s... [", options[i].name);
        for (int j = 0; j < options[i].execution_time / 100; j++) {
            printf("⚙");
            fflush(stdout);
            usleep(100000); // Simulate time passing
        }
        printf("] Done!\n");
        fflush(stdout);
    }
}