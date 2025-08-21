//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be stored in the database
#define MAX_ITEMS 100

// Define the structure of each item in the database
typedef struct {
    char name[50];
    int quantity;
} Item;

// Initialize the database with empty items
Item database[MAX_ITEMS];

// Function to add an item to the database
void addItem(char* name, int quantity) {
    // Search for an empty slot in the database
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(database[i].name, "") == 0) {
            // Found an empty slot, add the new item
            strcpy(database[i].name, name);
            database[i].quantity = quantity;
            printf("Added %d units of %s to the database.\n", quantity, name);
            return;
        }
    }
    // No empty slots found, database is full
    printf("Error: Database is full.\n");
}

// Function to remove an item from the database
void removeItem(char* name) {
    // Search for the item in the database
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(database[i].name, name) == 0) {
            // Found the item, remove it from the database
            strcpy(database[i].name, "");
            printf("Removed %s from the database.\n", name);
            return;
        }
    }
    // Item not found in the database
    printf("Error: Item not found in the database.\n");
}

// Function to display the contents of the database
void displayDatabase() {
    printf("=== Post-Apocalyptic Database ===\n");
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(database[i].name, "")!= 0) {
            printf("%s: %d units\n", database[i].name, database[i].quantity);
        }
    }
    printf("\n");
}

int main() {
    // Initialize the database with empty items
    memset(database, 0, sizeof(database));

    // Example usage
    addItem("Water", 10);
    addItem("Food", 20);
    displayDatabase();
    removeItem("Water");
    displayDatabase();

    return 0;
}