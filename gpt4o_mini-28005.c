//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_BOOT_OPTIONS 5
#define MAX_OPTION_LENGTH 50

typedef struct BootOption {
    char name[MAX_OPTION_LENGTH];
    int weight;
} BootOption;

void initializeBootOptions(BootOption *options) {
    strncpy(options[0].name, "Linux Mint", MAX_OPTION_LENGTH);
    options[0].weight = 5;

    strncpy(options[1].name, "Ubuntu", MAX_OPTION_LENGTH);
    options[1].weight = 3;

    strncpy(options[2].name, "Windows", MAX_OPTION_LENGTH);
    options[2].weight = 7;

    strncpy(options[3].name, "Arch Linux", MAX_OPTION_LENGTH);
    options[3].weight = 4;

    strncpy(options[4].name, "Fedora", MAX_OPTION_LENGTH);
    options[4].weight = 4;
}

void displayBootOptions(BootOption *options, int count) {
    printf("Available Boot Options:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (Weight: %d)\n", i + 1, options[i].name, options[i].weight);
    }
}

void optimizeBootOrder(BootOption *options, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (options[j].weight < options[j + 1].weight) {
                BootOption temp = options[j];
                options[j] = options[j + 1];
                options[j + 1] = temp;
            }
        }
    }
}

void saveBootOrderToFile(BootOption *options, int count) {
    FILE *file = fopen("boot_order.txt", "w");
    if (file == NULL) {
        perror("Failed to create boot order file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s (Weight: %d)\n", options[i].name, options[i].weight);
    }

    fclose(file);
    printf("Boot order saved to 'boot_order.txt'\n");
}

void performRandomSleep() {
    srand(time(NULL));
    int sleep_time = rand() % 6 + 2; // Random sleep between 2 to 7 seconds
    printf("Performing sleep for %d seconds...\n", sleep_time);
    sleep(sleep_time);
}

int main() {
    BootOption bootOptions[MAX_BOOT_OPTIONS];
    initializeBootOptions(bootOptions);

    performRandomSleep();

    printf("\nBefore Optimization:\n");
    displayBootOptions(bootOptions, MAX_BOOT_OPTIONS);

    optimizeBootOrder(bootOptions, MAX_BOOT_OPTIONS);

    printf("\nAfter Optimization:\n");
    displayBootOptions(bootOptions, MAX_BOOT_OPTIONS);

    saveBootOrderToFile(bootOptions, MAX_BOOT_OPTIONS);

    printf("Boot options optimized successfully. Exiting...\n");

    return EXIT_SUCCESS;
}