//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: complex
#include <stdio.h>
#include <stdlib.h>

// Function to add an item to the inventory
void addItem(int* items, int size, int item) {
    items[size] = item;
    size++;
}

// Function to remove an item from the inventory
void removeItem(int* items, int size, int item) {
    for (int i = 0; i < size; i++) {
        if (items[i] == item) {
            for (int j = i; j < size - 1; j++) {
                items[j] = items[j + 1];
            }
            size--;
            return;
        }
    }
}

// Function to display the inventory
void displayInventory(int* items, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", items[i]);
    }
    printf("\n");
}

int main() {
    int items[100];
    int size = 0;

    // Add items to the inventory
    addItem(items, size, 1);
    addItem(items, size, 2);
    addItem(items, size, 3);
    addItem(items, size, 4);
    addItem(items, size, 5);

    // Display the inventory
    printf("Initial Inventory: ");
    displayInventory(items, size);

    // Remove an item from the inventory
    removeItem(items, size, 3);

    // Display the updated inventory
    printf("Updated Inventory: ");
    displayInventory(items, size);

    return 0;
}