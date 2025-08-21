//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

// Define the number of items in the warehouse
#define NUM_ITEMS 10

// Define the item structure
typedef struct item {
    char name[20];
    int quantity;
    float price;
} item_t;

// Create an array of items
item_t items[NUM_ITEMS];

// Function to add an item to the warehouse
void add_item(char* name, int quantity, float price) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    // If no empty slot is found, print an error message
    printf("Error: Unable to add item.\n");
}

// Function to remove an item from the warehouse
void remove_item(char* name) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            items[i].quantity = 0;
            items[i].price = 0.0f;
            return;
        }
    }
    // If the item is not found, print an error message
    printf("Error: Item not found.\n");
}

// Function to update the quantity of an item
void update_quantity(char* name, int quantity) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }
    // If the item is not found, print an error message
    printf("Error: Item not found.\n");
}

// Function to calculate the total cost of items in the warehouse
float calculate_total_cost() {
    float total_cost = 0.0f;
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            total_cost += items[i].quantity * items[i].price;
        }
    }
    return total_cost;
}

int main() {
    // Add items to the warehouse
    add_item("Item 1", 10, 10.0f);
    add_item("Item 2", 20, 12.0f);
    add_item("Item 3", 30, 14.0f);

    // Remove items from the warehouse
    remove_item("Item 2");

    // Update the quantity of an item
    update_quantity("Item 1", 15);

    // Calculate the total cost of items in the warehouse
    float total_cost = calculate_total_cost();
    printf("Total cost: $%.2f\n", total_cost);

    return 0;
}