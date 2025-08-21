//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define NUM_ITEMS 10

// Define the item structure
typedef struct {
    int id;
    char name[50];
    float price;
    int quantity;
} Item;

// Function to print out the items in the warehouse
void printItems(Item items[], int numItems) {
    for (int i = 0; i < numItems; i++) {
        printf("Item %d: %s - $%.2f (%d)\n", i + 1, items[i].name, items[i].price, items[i].quantity);
    }
}

// Function to add an item to the warehouse
void addItem(Item items[], int numItems, int id, char name[], float price, int quantity) {
    if (numItems >= NUM_ITEMS) {
        printf("Error: Warehouse is full.\n");
    } else {
        for (int i = 0; i < numItems; i++) {
            if (items[i].id == id) {
                printf("Error: Item already exists.\n");
            }
        }

        items[numItems].id = id;
        strcpy(items[numItems].name, name);
        items[numItems].price = price;
        items[numItems].quantity = quantity;
        printf("Item added successfully.\n");
    }
}

// Function to remove an item from the warehouse
void removeItem(Item items[], int numItems, int id) {
    for (int i = 0; i < numItems; i++) {
        if (items[i].id == id) {
            for (int j = i; j < numItems - 1; j++) {
                items[j] = items[j + 1];
            }

            numItems--;
            printf("Item removed successfully.\n");
            return;
        }
    }

    printf("Error: Item not found.\n");
}

// Function to update an item in the warehouse
void updateItem(Item items[], int numItems, int id, char name[], float price, int quantity) {
    for (int i = 0; i < numItems; i++) {
        if (items[i].id == id) {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            printf("Item updated successfully.\n");
            return;
        }
    }

    printf("Error: Item not found.\n");
}

// Main function
int main() {
    Item items[NUM_ITEMS];

    // Add some items to the warehouse
    addItem(items, NUM_ITEMS, 1, "Apple", 1.99, 10);
    addItem(items, NUM_ITEMS, 2, "Banana", 0.99, 20);
    addItem(items, NUM_ITEMS, 3, "Orange", 1.49, 5);

    // Print out the items in the warehouse
    printItems(items, NUM_ITEMS);

    // Remove an item from the warehouse
    removeItem(items, NUM_ITEMS, 2);

    // Print out the updated items in the warehouse
    printItems(items, NUM_ITEMS);

    // Update an item in the warehouse
    updateItem(items, NUM_ITEMS, 3, "Mango", 2.49, 15);

    // Print out the updated items in the warehouse
    printItems(items, NUM_ITEMS);

    return 0;
}