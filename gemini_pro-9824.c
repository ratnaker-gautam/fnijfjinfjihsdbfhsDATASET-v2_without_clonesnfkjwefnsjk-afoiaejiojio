//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the warehouse
#define MAX_ITEMS 100

// Define the maximum length of an item name
#define MAX_NAME_LENGTH 50

// Define the warehouse structure
typedef struct {
  char name[MAX_NAME_LENGTH];
  int quantity;
  float price;
} item_t;

// Create an array of items to represent the warehouse
item_t warehouse[MAX_ITEMS];

// Initialize the warehouse with some sample data
void initialize_warehouse() {
  strcpy(warehouse[0].name, "Flour");
  warehouse[0].quantity = 50;
  warehouse[0].price = 10.0;

  strcpy(warehouse[1].name, "Sugar");
  warehouse[1].quantity = 25;
  warehouse[1].price = 12.0;

  strcpy(warehouse[2].name, "Salt");
  warehouse[2].quantity = 10;
  warehouse[2].price = 5.0;
}

// Print the contents of the warehouse
void print_warehouse() {
  printf("Warehouse Contents:\n");
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (warehouse[i].quantity > 0) {
      printf("%s: %d units, $%.2f each\n", warehouse[i].name, warehouse[i].quantity, warehouse[i].price);
    }
  }
}

// Find an item in the warehouse by name
item_t* find_item(char* name) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(warehouse[i].name, name) == 0) {
      return &warehouse[i];
    }
  }

  return NULL;
}

// Add an item to the warehouse
void add_item(char* name, int quantity, float price) {
  item_t* item = find_item(name);
  if (item == NULL) {
    // Item not found, create a new one
    for (int i = 0; i < MAX_ITEMS; i++) {
      if (warehouse[i].quantity == 0) {
        strcpy(warehouse[i].name, name);
        warehouse[i].quantity = quantity;
        warehouse[i].price = price;
        return;
      }
    }

    // Warehouse is full, cannot add the item
    printf("Warehouse is full, cannot add the item.\n");
  } else {
    // Item found, update the quantity and price
    item->quantity += quantity;
    item->price = price;
  }
}

// Remove an item from the warehouse
void remove_item(char* name) {
  item_t* item = find_item(name);
  if (item == NULL) {
    // Item not found, cannot remove it
    printf("Item not found, cannot remove it.\n");
  } else {
    // Item found, set the quantity to 0
    item->quantity = 0;
  }
}

// Get the total value of the warehouse
float get_total_value() {
  float total_value = 0.0;
  for (int i = 0; i < MAX_ITEMS; i++) {
    total_value += warehouse[i].quantity * warehouse[i].price;
  }

  return total_value;
}

// Main function
int main() {
  // Initialize the warehouse
  initialize_warehouse();

  // Print the contents of the warehouse
  print_warehouse();

  // Find an item in the warehouse
  item_t* flour = find_item("Flour");
  if (flour != NULL) {
    printf("Found flour: %d units, $%.2f each\n", flour->quantity, flour->price);
  } else {
    printf("Flour not found.\n");
  }

  // Add an item to the warehouse
  add_item("Tea", 20, 15.0);

  // Print the contents of the warehouse
  print_warehouse();

  // Remove an item from the warehouse
  remove_item("Salt");

  // Print the contents of the warehouse
  print_warehouse();

  // Get the total value of the warehouse
  float total_value = get_total_value();
  printf("Total value of the warehouse: $%.2f\n", total_value);

  return 0;
}