//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: portable
#include <stdio.h>
#include <stdlib.h>

// Define maximum warehouse capacity
#define CAPACITY 100

// Define structure for item in warehouse
typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

// Function to add item to warehouse
void addItem(Item items[], int size, int capacity, char name[], int quantity, float price) {
    // Check if there is space in the warehouse
    if (size >= capacity) {
        printf("Warehouse is full. Cannot add %s.\n", name);
        return;
    }

    // Add item to warehouse
    strcpy(items[size].name, name);
    items[size].quantity = quantity;
    items[size].price = price;
    size++;
}

// Function to remove item from warehouse
void removeItem(Item items[], int size, int capacity, char name[]) {
    // Search for item in warehouse
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(items[i].name, name) == 0) {
            // Remove item from warehouse
            size--;
            while (i < size) {
                strcpy(items[i].name, items[i+1].name);
                items[i].quantity = items[i+1].quantity;
                items[i].price = items[i+1].price;
                i++;
            }
            return;
        }
    }

    // Item not found in warehouse
    printf("Item %s not found in warehouse.\n", name);
}

// Function to display items in warehouse
void displayItems(Item items[], int size) {
    printf("Items in warehouse:\n");
    printf("---------------------\n");
    printf("Name\tQuantity\tPrice\n");
    int i;
    for (i = 0; i < size; i++) {
        printf("%s\t%d\t%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

// Main function
int main() {
    // Initialize items in warehouse
    Item items[CAPACITY];
    int size = 0;

    // Add items to warehouse
    addItem(items, size, CAPACITY, "Laptop", 10, 500.00);
    addItem(items, size, CAPACITY, "Monitor", 5, 200.00);
    addItem(items, size, CAPACITY, "Keyboard", 20, 50.00);

    // Display items in warehouse
    displayItems(items, size);

    // Remove item from warehouse
    removeItem(items, size, CAPACITY, "Keyboard");

    // Display items in warehouse after removal
    displayItems(items, size);

    return 0;
}