//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_BOOT_ITEMS 10
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int priority;
} BootItem;

void printBootMenu(BootItem items[], int count) {
    printf("\n🎉 Welcome to the Happy Boot Optimizer! 🎉\n");
    printf("Here are your boot items:\n");
    for (int i = 0; i < count; i++) {
        printf("  %d. %s (Priority: %d)\n", i + 1, items[i].name, items[i].priority);
    }
    printf("\n");
}

void sortBootItems(BootItem items[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (items[j].priority > items[j + 1].priority) {
                BootItem temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

void displayOptimizedOrder(BootItem items[], int count) {
    printf("🎊 Optimized Boot Order 🎊\n");
    for (int i = 0; i < count; i++) {
        printf("  %d. %s (Priority: %d)\n", i + 1, items[i].name, items[i].priority);
    }
    printf("\n");
}

void generateRandomBootItems(BootItem items[], int count) {
    srand(time(NULL));
    for (int i = 0; i < count; i++) {
        snprintf(items[i].name, NAME_LENGTH, "Service %d", i + 1);
        items[i].priority = rand() % 100 + 1; // Priority between 1 and 100
    }
}

int main() {
    BootItem items[MAX_BOOT_ITEMS];
    int itemCount = MAX_BOOT_ITEMS;

    // Generating random boot items
    generateRandomBootItems(items, itemCount);

    // Printing original boot menu
    printBootMenu(items, itemCount);
    
    // Sorting items by priority
    sortBootItems(items, itemCount);

    // Displaying optimized order
    displayOptimizedOrder(items, itemCount);

    // Happy Completion Message
    printf("🌈 Your boot order has been optimized successfully! 🌈\n");
    printf("💻 Happy booting! 💻\n");

    return 0;
}