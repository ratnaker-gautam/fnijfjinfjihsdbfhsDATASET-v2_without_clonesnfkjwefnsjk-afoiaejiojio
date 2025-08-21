//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int id;
    int condition; // 0 for broken, 1 for usable
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int itemCount;
} Inventory;

void initializeInventory(Inventory *inventory) {
    inventory->itemCount = 0;
}

void addItem(Inventory *inventory, const char *name, int id, int condition) {
    if (inventory->itemCount < MAX_ITEMS) {
        strncpy(inventory->items[inventory->itemCount].name, name, MAX_NAME_LENGTH);
        inventory->items[inventory->itemCount].id = id;
        inventory->items[inventory->itemCount].condition = condition;
        inventory->itemCount++;
    } else {
        printf("Inventory is full! Can't add more items.\n");
    }
}

void displayInventory(const Inventory *inventory) {
    printf("\n---- Scavenger's Inventory ----\n");
    for (int i = 0; i < inventory->itemCount; i++) {
        printf("Item %d: %s (ID: %d, Condition: %s)\n", 
               i + 1, 
               inventory->items[i].name, 
               inventory->items[i].id, 
               inventory->items[i].condition == 1 ? "Usable" : "Broken");
    }
    printf("---------------------------------\n");
}

int linearSearch(Inventory *inventory, const char *itemName) {
    for (int i = 0; i < inventory->itemCount; i++) {
        if (strcmp(inventory->items[i].name, itemName) == 0) {
            return i; // Returning index of found item
        }
    }
    return -1; // Item not found
}

void scavengerGame() {
    Inventory inventory;
    initializeInventory(&inventory);
    
    // Simulating adding items found in the wasteland
    addItem(&inventory, "Rusty Blade", 101, 1);
    addItem(&inventory, "Broken Radio", 102, 0);
    addItem(&inventory, "Water Bottle", 103, 1);
    addItem(&inventory, "Faded Map", 104, 1);
    
    displayInventory(&inventory);
    
    char searchItem[MAX_NAME_LENGTH];
    printf("Enter the name of the item to search: ");
    fgets(searchItem, sizeof(searchItem), stdin);
    searchItem[strcspn(searchItem, "\n")] = 0;  // Remove newline character
    
    int searchResult = linearSearch(&inventory, searchItem);
    if (searchResult != -1) {
        printf("Item found: %s (ID: %d, Condition: %s)\n", 
               inventory.items[searchResult].name, 
               inventory.items[searchResult].id,
               inventory.items[searchResult].condition == 1 ? "Usable" : "Broken");
    } else {
        printf("Item '%s' not found in the wasteland inventory.\n", searchItem);
    }
}

int main() {
    printf("Welcome, lone scavenger!\n");
    printf("In this post-apocalyptic world, you must keep track of resources.\n");

    scavengerGame();
    
    printf("Stay safe out there. The harsh world awaits...\n");
    return 0;
}