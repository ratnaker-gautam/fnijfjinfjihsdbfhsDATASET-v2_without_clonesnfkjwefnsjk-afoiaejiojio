//GPT-4o-mini DATASET v1.0 Category: Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_DESCRIPTION 256

typedef struct {
    char name[MAX_DESCRIPTION];
    int collected;
} Item;

typedef struct {
    char description[MAX_DESCRIPTION];
    Item items[MAX_ITEMS];
    int numItems;
} Location;

void initLocation(Location *loc, const char *desc) {
    strncpy(loc->description, desc, MAX_DESCRIPTION);
    loc->numItems = 0;
}

void addItemToLocation(Location *loc, const char *itemName) {
    if (loc->numItems < MAX_ITEMS) {
        strncpy(loc->items[loc->numItems].name, itemName, MAX_DESCRIPTION);
        loc->items[loc->numItems].collected = 0;
        loc->numItems++;
    }
}

void displayLocation(Location *loc) {
    printf("You are here:\n");
    printf("%s\n", loc->description);
    printf("Items available:\n");
    for (int i = 0; i < loc->numItems; i++) {
        if (!loc->items[i].collected) {
            printf("- %s\n", loc->items[i].name);
        }
    }
}

void collectItem(Location *loc, const char *itemName) {
    for (int i = 0; i < loc->numItems; i++) {
        if (strcmp(loc->items[i].name, itemName) == 0 && !loc->items[i].collected) {
            loc->items[i].collected = 1;
            printf("You have collected: %s\n", itemName);
            return;
        }
    }
    printf("Item not found or already collected.\n");
}

void displayItems(Location *loc) {
    printf("You have:\n");
    for (int i = 0; i < loc->numItems; i++) {
        if (loc->items[i].collected) {
            printf("- %s\n", loc->items[i].name);
        }
    }
}

int main() {
    Location meadow;
    initLocation(&meadow, "A beautiful sunny meadow filled with wildflowers and gentle breezes.");

    addItemToLocation(&meadow, "Daisy");
    addItemToLocation(&meadow, "Butterfly");

    int choice;
    char command[MAX_DESCRIPTION];

    while (1) {
        displayLocation(&meadow);
        printf("What do you want to do? (1: Collect item, 2: Show collected items, 3: Quit)\n");
        scanf("%d", &choice);
        getchar();  // Clear the newline character from input buffer

        switch (choice) {
            case 1:
                printf("Enter the name of the item to collect: ");
                fgets(command, MAX_DESCRIPTION, stdin);
                command[strcspn(command, "\n")] = '\0';  // Remove newline character
                collectItem(&meadow, command);
                break;
            case 2:
                displayItems(&meadow);
                break;
            case 3:
                printf("Thank you for exploring the peaceful nature!\n");
                return 0;
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}