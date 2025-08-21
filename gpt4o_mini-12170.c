//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_BOOT_DEVICES 10
#define BUFFER_SIZE 256

typedef struct {
    char name[BUFFER_SIZE];
    int priority;
} BootDevice;

typedef struct {
    BootDevice devices[MAX_BOOT_DEVICES];
    int count;
} BootConfig;

void initializeBootConfig(BootConfig* config) {
    config->count = 0;
}

void addBootDevice(BootConfig* config, const char* name, int priority) {
    if (config->count < MAX_BOOT_DEVICES) {
        strncpy(config->devices[config->count].name, name, BUFFER_SIZE);
        config->devices[config->count].priority = priority;
        config->count++;
    } else {
        printf("Max boot devices reached!\n");
    }
}

void displayBootDevices(const BootConfig* config) {
    printf("Boot Devices:\n");
    for (int i = 0; i < config->count; i++) {
        printf("%d: %s (Priority: %d)\n", i + 1, config->devices[i].name, config->devices[i].priority);
    }
}

int compareBootDevices(const void* a, const void* b) {
    return ((BootDevice*)b)->priority - ((BootDevice*)a)->priority; // higher priority first
}

void optimizeBootOrder(BootConfig* config) {
    qsort(config->devices, config->count, sizeof(BootDevice), compareBootDevices);
}

void saveBootConfig(const BootConfig* config, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Unable to open file for saving boot configuration");
        return;
    }
    
    for (int i = 0; i < config->count; i++) {
        fprintf(file, "%s %d\n", config->devices[i].name, config->devices[i].priority);
    }
    
    fclose(file);
}

void loadBootConfig(BootConfig* config, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file for loading boot configuration");
        return;
    }
    
    initializeBootConfig(config);

    while (fscanf(file, "%s %d", config->devices[config->count].name, &config->devices[config->count].priority) == 2) {
        config->count++;
        if (config->count >= MAX_BOOT_DEVICES) {
            break;
        }
    }
    
    fclose(file);
}

void executeBootOrder(const BootConfig* config) {
    printf("\nStarting the boot sequence in optimized order:\n");
    for (int i = 0; i < config->count; i++) {
        printf("Booting from %s...\n", config->devices[i].name);
        // Simulate booting time
        sleep(1); // In real application, replace this with actual boot logic
    }
    printf("All devices booted successfully!\n");
}

int main() {
    BootConfig bootConfig;
    initializeBootConfig(&bootConfig);

    addBootDevice(&bootConfig, "SSD", 5);
    addBootDevice(&bootConfig, "HDD", 3);
    addBootDevice(&bootConfig, "USB", 4);
    addBootDevice(&bootConfig, "Network", 2);

    displayBootDevices(&bootConfig);
    
    printf("\nOptimizing the boot order...\n");
    optimizeBootOrder(&bootConfig);
    displayBootDevices(&bootConfig);

    const char* configFilename = "boot_config.txt";
    saveBootConfig(&bootConfig, configFilename);
    printf("Boot configuration saved to %s\n", configFilename);

    BootConfig loadedConfig;
    loadBootConfig(&loadedConfig, configFilename);
    printf("\nLoaded Boot Configuration:\n");
    displayBootDevices(&loadedConfig);

    executeBootOrder(&loadedConfig);
    
    return 0;
}