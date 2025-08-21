//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store warehouse item details
typedef struct item {
    char name[50];
    int quantity;
    float price;
} Item;

// Array of items in the warehouse
Item warehouse[100];

// Function to add a new item to the warehouse
void add_item(char *name, int quantity, float price) {
    // Find the first empty slot in the warehouse
    int i;
    for (i = 0; i < 100; i++) {
        if (warehouse[i].quantity == 0) {
            break;
        }
    }

    // If there are no empty slots, print an error message
    if (i == 100) {
        printf("Warehouse is full!\n");
        return;
    }

    // Copy the item details into the warehouse
    strcpy(warehouse[i].name, name);
    warehouse[i].quantity = quantity;
    warehouse[i].price = price;
}

// Function to remove an item from the warehouse
void remove_item(char *name, int quantity) {
    // Find the item in the warehouse
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            break;
        }
    }

    // If the item is not found, print an error message
    if (i == 100) {
        printf("Item not found in warehouse!\n");
        return;
    }

    // Decrease the quantity of the item
    warehouse[i].quantity -= quantity;

    // If the quantity of the item is now 0, remove the item from the warehouse
    if (warehouse[i].quantity == 0) {
        strcpy(warehouse[i].name, "");
    }
}

// Function to print the items in the warehouse
void print_warehouse() {
    // Print the header
    printf("Name\tQuantity\tPrice\n");

    // Print the items
    int i;
    for (i = 0; i < 100; i++) {
        if (warehouse[i].quantity > 0) {
            printf("%s\t%d\t%.2f\n", warehouse[i].name, warehouse[i].quantity, warehouse[i].price);
        }
    }
}

// Main function
int main() {
    // Add some items to the warehouse
    add_item("Apple", 10, 1.00);
    add_item("Banana", 20, 1.50);
    add_item("Orange", 30, 2.00);

    // Print the items in the warehouse
    print_warehouse();

    // Remove some items from the warehouse
    remove_item("Apple", 5);
    remove_item("Banana", 10);

    // Print the items in the warehouse
    print_warehouse();

    return 0;
}