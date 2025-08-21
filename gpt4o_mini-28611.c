//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Define constants for the boot optimizer
#define MAX_BOOT_ITEMS 10
#define MAX_ITEM_LENGTH 50

// Struct to hold boot item information
typedef struct {
    char name[MAX_ITEM_LENGTH];
    int priority;
} BootItem;

// Function prototypes
void displayBootItems(BootItem items[], int count);
void sortBootItems(BootItem items[], int count);
void addBootItem(BootItem items[], int *count, const char *name, int priority);
void removeBootItem(BootItem items[], int *count, const char *name);
void optimizeBootOrder(BootItem items[], int count);
void displayInstructions();

int main() {
    BootItem bootItems[MAX_BOOT_ITEMS];
    int itemCount = 0;
    char input[MAX_ITEM_LENGTH];
    int priority, option;

    displayInstructions();

    while (1) {
        printf("\nChoose an option:\n1. Add Boot Item\n2. Remove Boot Item\n3. Optimize Boot Order\n4. Display Boot Items\n5. Exit\n");
        printf("Enter your choice: ");
        fgets(input, sizeof(input), stdin);
        option = atoi(input);

        switch (option) {
            case 1:
                if (itemCount < MAX_BOOT_ITEMS) {
                    printf("Enter boot item name: ");
                    fgets(bootItems[itemCount].name, sizeof(bootItems[itemCount].name), stdin);
                    bootItems[itemCount].name[strcspn(bootItems[itemCount].name, "\n")] = 0; // Remove newline
                    printf("Enter boot item priority (higher number for higher priority): ");
                    fgets(input, sizeof(input), stdin);
                    priority = atoi(input);
                    addBootItem(bootItems, &itemCount, bootItems[itemCount].name, priority);
                } else {
                    printf("Boot item limit reached!\n");
                }
                break;
            case 2:
                printf("Enter boot item name to remove: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = 0; // Remove newline
                removeBootItem(bootItems, &itemCount, input);
                break;
            case 3:
                optimizeBootOrder(bootItems, itemCount);
                break;
            case 4:
                displayBootItems(bootItems, itemCount);
                break;
            case 5:
                printf("Exiting the boot optimizer.\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    return 0;
}

void displayInstructions() {
    printf("=== Boot Optimizer ===\n");
    printf("This program allows you to manage your boot items.\n");
    printf("You can add, remove, optimize, and display boot items based on their priority.\n");
    printf("======================\n");
}

void displayBootItems(BootItem items[], int count) {
    if (count == 0) {
        printf("No boot items configured.\n");
        return;
    }
    
    printf("\nBoot Items:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (Priority: %d)\n", i + 1, items[i].name, items[i].priority);
    }
}

void sortBootItems(BootItem items[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (items[j].priority < items[j + 1].priority) {
                BootItem temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

void addBootItem(BootItem items[], int *count, const char *name, int priority) {
    strncpy(items[*count].name, name, MAX_ITEM_LENGTH);
    items[*count].priority = priority;
    (*count)++;
    printf("Boot item '%s' added with priority %d.\n", name, priority);
}

void removeBootItem(BootItem items[], int *count, const char *name) {
    for (int i = 0; i < *count; i++) {
        if (strcmp(items[i].name, name) == 0) {
            for (int j = i; j < *count - 1; j++) {
                items[j] = items[j + 1];
            }
            (*count)--;
            printf("Boot item '%s' removed successfully.\n", name);
            return;
        }
    }
    printf("Boot item '%s' not found.\n", name);
}

void optimizeBootOrder(BootItem items[], int count) {
    sortBootItems(items, count);
    printf("Boot order optimized based on priority!\n");
}