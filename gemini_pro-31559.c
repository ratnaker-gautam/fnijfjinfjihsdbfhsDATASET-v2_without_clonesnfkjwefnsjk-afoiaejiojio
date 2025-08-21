//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants for warehouse capacity and item types
#define MAX_ITEMS    20
#define MAX_TYPES     5
#define MAX_NAME_LEN 50

// Item types
typedef enum {
    FOOD,
    DRINKS,
    ELECTRONICS,
    CLOTHES,
    OTHER
} item_type_t;

// Item structure
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    item_type_t type;
    int quantity;
    float price;
} item_t;

// Warehouse structure
typedef struct {
    item_t items[MAX_ITEMS];
    int num_items;
    float total_revenue;
} warehouse_t;

// Warehouse management system functions
void add_item(warehouse_t *warehouse, item_t item);
void remove_item(warehouse_t *warehouse, int id);
void update_item(warehouse_t *warehouse, int id, item_t item);
void list_items(warehouse_t *warehouse);
void search_items(warehouse_t *warehouse, char *name);
void calculate_revenue(warehouse_t *warehouse);

// Main function
int main() {
    // Create a new warehouse
    warehouse_t warehouse;
    warehouse.num_items = 0;
    warehouse.total_revenue = 0.0;

    // Add some items to the warehouse
    item_t item1 = {1, "Apple", FOOD, 10, 1.0};
    add_item(&warehouse, item1);
    item_t item2 = {2, "Orange", FOOD, 15, 1.2};
    add_item(&warehouse, item2);
    item_t item3 = {3, "TV", ELECTRONICS, 5, 200.0};
    add_item(&warehouse, item3);

    // List the items in the warehouse
    printf("Items in the warehouse:\n");
    list_items(&warehouse);

    // Search for an item in the warehouse
    printf("Searching for item with name \"Apple\":\n");
    search_items(&warehouse, "Apple");

    // Update an item in the warehouse
    printf("Updating item with id 3:\n");
    item_t item3_updated = {3, "TV 4K", ELECTRONICS, 5, 250.0};
    update_item(&warehouse, 3, item3_updated);

    // Calculate the total revenue of the warehouse
    calculate_revenue(&warehouse);

    // Print the total revenue
    printf("Total revenue of the warehouse: %.2f\n", warehouse.total_revenue);

    return 0;
}

// Function to add an item to the warehouse
void add_item(warehouse_t *warehouse, item_t item) {
    // Check if the warehouse is full
    if (warehouse->num_items == MAX_ITEMS) {
        printf("Error: Warehouse is full\n");
        return;
    }

    // Add the item to the warehouse
    warehouse->items[warehouse->num_items] = item;
    warehouse->num_items++;
}

// Function to remove an item from the warehouse
void remove_item(warehouse_t *warehouse, int id) {
    // Find the item with the given id
    int index = -1;
    for (int i = 0; i < warehouse->num_items; i++) {
        if (warehouse->items[i].id == id) {
            index = i;
            break;
        }
    }

    // Check if the item was found
    if (index == -1) {
        printf("Error: Item not found\n");
        return;
    }

    // Remove the item from the warehouse
    for (int i = index; i < warehouse->num_items - 1; i++) {
        warehouse->items[i] = warehouse->items[i + 1];
    }
    warehouse->num_items--;
}

// Function to update an item in the warehouse
void update_item(warehouse_t *warehouse, int id, item_t item) {
    // Find the item with the given id
    int index = -1;
    for (int i = 0; i < warehouse->num_items; i++) {
        if (warehouse->items[i].id == id) {
            index = i;
            break;
        }
    }

    // Check if the item was found
    if (index == -1) {
        printf("Error: Item not found\n");
        return;
    }

    // Update the item in the warehouse
    warehouse->items[index] = item;
}

// Function to list the items in the warehouse
void list_items(warehouse_t *warehouse) {
    for (int i = 0; i < warehouse->num_items; i++) {
        item_t item = warehouse->items[i];
        printf("Item %d:\n", item.id);
        printf("  Name: %s\n", item.name);
        printf("  Type: %d\n", item.type);
        printf("  Quantity: %d\n", item.quantity);
        printf("  Price: %.2f\n", item.price);
        printf("\n");
    }
}

// Function to search for items in the warehouse by name
void search_items(warehouse_t *warehouse, char *name) {
    for (int i = 0; i < warehouse->num_items; i++) {
        item_t item = warehouse->items[i];
        if (strcmp(item.name, name) == 0) {
            printf("Item %d:\n", item.id);
            printf("  Name: %s\n", item.name);
            printf("  Type: %d\n", item.type);
            printf("  Quantity: %d\n", item.quantity);
            printf("  Price: %.2f\n", item.price);
            printf("\n");
        }
    }
}

// Function to calculate the total revenue of the warehouse
void calculate_revenue(warehouse_t *warehouse) {
    for (int i = 0; i < warehouse->num_items; i++) {
        item_t item = warehouse->items[i];
        warehouse->total_revenue += item.quantity * item.price;
    }
}