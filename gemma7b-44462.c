//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_LOCATIONS 10

typedef struct Item {
    char name[20];
    int quantity;
    int location;
} Item;

typedef struct Location {
    int number;
    Item items[MAX_ITEMS];
} Location;

Location locations[MAX_LOCATIONS];

void updateItemQuantity(char* itemName, int newQuantity) {
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        for (int j = 0; j < MAX_ITEMS; j++) {
            if (strcmp(locations[i].items[j].name, itemName) == 0) {
                locations[i].items[j].quantity = newQuantity;
            }
        }
    }
}

void printItemLocation(char* itemName) {
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        for (int j = 0; j < MAX_ITEMS; j++) {
            if (strcmp(locations[i].items[j].name, itemName) == 0) {
                printf("Item: %s, Location: %d\n", locations[i].items[j].name, locations[i].items[j].location);
            }
        }
    }
}

int main() {
    // Create some items
    Item items[MAX_ITEMS] = {
        {"Apple", 10, 1},
        {"Banana", 5, 2},
        {"Orange", 7, 3}
    };

    // Create some locations
    Location locations[MAX_LOCATIONS] = {
        {1, items},
        {2, items},
        {3, items}
    };

    // Update item quantity
    updateItemQuantity("Apple", 15);

    // Print item location
    printItemLocation("Banana");

    return 0;
}