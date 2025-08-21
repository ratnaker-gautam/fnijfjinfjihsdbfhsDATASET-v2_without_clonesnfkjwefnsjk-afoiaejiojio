//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the warehouse
#define MAX_ITEMS 100

// Define the structure of an item in the warehouse
typedef struct item {
  char name[50]; // The name of the item
  int quantity; // The quantity of the item in stock
  float price; // The price of the item
} item;

// Create an array of items to represent the warehouse
item warehouse[MAX_ITEMS];

// Initialize the warehouse with some items
void initialize_warehouse() {
  strcpy(warehouse[0].name, "Apple");
  warehouse[0].quantity = 10;
  warehouse[0].price = 1.00;

  strcpy(warehouse[1].name, "Orange");
  warehouse[1].quantity = 15;
  warehouse[1].price = 1.50;

  strcpy(warehouse[2].name, "Banana");
  warehouse[2].quantity = 20;
  warehouse[2].price = 2.00;
}

// Print the contents of the warehouse
void print_warehouse() {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (warehouse[i].quantity > 0) {
      printf("%s: %d (%f)\n", warehouse[i].name, warehouse[i].quantity, warehouse[i].price);
    }
  }
}

// Add an item to the warehouse
void add_item(char *name, int quantity, float price) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(warehouse[i].name, name) == 0) {
      warehouse[i].quantity += quantity;
      return;
    }
  }

  // If the item does not already exist, add it to the warehouse
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (warehouse[i].quantity == 0) {
      strcpy(warehouse[i].name, name);
      warehouse[i].quantity = quantity;
      warehouse[i].price = price;
      return;
    }
  }

  // If the warehouse is full, print an error message
  printf("The warehouse is full. Cannot add any more items.\n");
}

// Remove an item from the warehouse
void remove_item(char *name, int quantity) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(warehouse[i].name, name) == 0) {
      warehouse[i].quantity -= quantity;
      if (warehouse[i].quantity <= 0) {
        warehouse[i].quantity = 0;
      }
      return;
    }
  }

  // If the item does not exist in the warehouse, print an error message
  printf("The item %s does not exist in the warehouse.\n", name);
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
  printf("Initial warehouse contents:\n");
  print_warehouse();

  // Add some items to the warehouse
  add_item("Apple", 5, 1.00);
  add_item("Orange", 10, 1.50);
  add_item("Banana", 15, 2.00);

  // Print the contents of the warehouse
  printf("\nWarehouse contents after adding items:\n");
  print_warehouse();

  // Remove some items from the warehouse
  remove_item("Apple", 3);
  remove_item("Orange", 5);
  remove_item("Banana", 10);

  // Print the contents of the warehouse
  printf("\nWarehouse contents after removing items:\n");
  print_warehouse();

  // Get the total value of the warehouse
  float total_value = get_total_value();
  printf("\nTotal value of the warehouse: %.2f\n", total_value);

  return 0;
}