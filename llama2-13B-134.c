//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100
#define MAX_ITEMS 10

struct item {
    char name[MAX_LEN];
    int quantity;
};

struct inventory {
    struct item items[MAX_ITEMS];
    int capacity;
};

int main(void) {
    struct inventory inv;
    char input[MAX_LEN];
    int i, j;

    // Initialize inventory with 10 slots
    inv.capacity = MAX_ITEMS;
    for (i = 0; i < MAX_ITEMS; i++) {
        inv.items[i].name[0] = '\0';
        inv.items[i].quantity = 0;
    }

    // Ask user for items to add to inventory
    printf("Welcome, brave adventurer! What items would you like to bring on your quest?\n");
    while (1) {
        printf("Enter item name (or 'done' to stop): ");
        fgets(input, MAX_LEN, stdin);

        // Check if user entered a valid item name
        for (j = 0; j < MAX_ITEMS; j++) {
            if (strcmp(input, inv.items[j].name) == 0) {
                // Item already in inventory, increase quantity
                inv.items[j].quantity += 1;
                break;
            }
        }

        // If item not found, add it to inventory
        if (j == MAX_ITEMS) {
            for (j = 0; j < MAX_ITEMS; j++) {
                if (inv.items[j].name[0] == '\0') {
                    strcpy(inv.items[j].name, input);
                    inv.items[j].quantity = 1;
                    break;
                }
            }
        }

        // Check if inventory is full
        if (inv.capacity <= j) {
            printf("Inventory full! Choose fewer items or upgrade your pack.\n");
            break;
        }
    }

    // Print inventory
    printf("Your questing gear:\n");
    for (i = 0; i < MAX_ITEMS; i++) {
        if (inv.items[i].name[0] != '\0') {
            printf("%d x %s\n", inv.items[i].quantity, inv.items[i].name);
        }
    }

    // Ask user to confirm before exiting
    printf("Ready to set forth? (y/n)\n");
    char confirm[2];
    fgets(confirm, 2, stdin);
    if (confirm[0] == 'y') {
        printf("Fare thee well, brave adventurer!\n");
    } else {
        printf("Beware the dragon, and the grumpy innkeeper.\n");
    }

    return 0;
}