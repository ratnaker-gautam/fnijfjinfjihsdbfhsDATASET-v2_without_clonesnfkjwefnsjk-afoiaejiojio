//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WAREHOUSE_SIZE 100
#define MAX_ITEM_WEIGHT 100

typedef struct {
  char name[50];
  int weight;
  int quantity;
} Item;

// Initialize the warehouse
void init_warehouse(Item warehouse[]) {
  // Seed the random number generator
  srand(time(NULL));

  // Generate random items and quantities
  for (int i = 0; i < WAREHOUSE_SIZE; i++) {
    sprintf(warehouse[i].name, "Item %d", i);
    warehouse[i].weight = rand() % MAX_ITEM_WEIGHT + 1;
    warehouse[i].quantity = rand() % 10 + 1;
  }
}

// Print the warehouse inventory
void print_warehouse(Item warehouse[]) {
  printf("Warehouse Inventory:\n");
  printf("%-20s%-10s%-10s\n", "Name", "Weight", "Quantity");
  for (int i = 0; i < WAREHOUSE_SIZE; i++) {
    printf("%-20s%-10d%-10d\n", warehouse[i].name, warehouse[i].weight, warehouse[i].quantity);
  }
}

// Add an item to the warehouse
void add_item(Item warehouse[], Item item) {
  // Find an empty spot in the warehouse
  int i = 0;
  while (warehouse[i].name[0] != '\0' && i < WAREHOUSE_SIZE) {
    i++;
  }

  // If there is no empty spot, the warehouse is full
  if (i == WAREHOUSE_SIZE) {
    printf("Warehouse is full!\n");
    return;
  }

  // Add the item to the warehouse
  warehouse[i] = item;
}

// Remove an item from the warehouse
void remove_item(Item warehouse[], char *name) {
  // Find the item in the warehouse
  int i = 0;
  while (strcmp(warehouse[i].name, name) != 0 && i < WAREHOUSE_SIZE) {
    i++;
  }

  // If the item is not found, it is not in the warehouse
  if (i == WAREHOUSE_SIZE) {
    printf("Item not found in warehouse!\n");
    return;
  }

  // Remove the item from the warehouse
  warehouse[i] = warehouse[WAREHOUSE_SIZE - 1];
  warehouse[WAREHOUSE_SIZE - 1].name[0] = '\0';
  warehouse[WAREHOUSE_SIZE - 1].weight = 0;
  warehouse[WAREHOUSE_SIZE - 1].quantity = 0;
}

// Get the total weight of the warehouse
int get_total_weight(Item warehouse[]) {
  int total_weight = 0;
  for (int i = 0; i < WAREHOUSE_SIZE; i++) {
    total_weight += warehouse[i].weight * warehouse[i].quantity;
  }
  return total_weight;
}

// Get the total value of the warehouse
int get_total_value(Item warehouse[]) {
  int total_value = 0;
  for (int i = 0; i < WAREHOUSE_SIZE; i++) {
    total_value += warehouse[i].weight * warehouse[i].quantity * 10;
  }
  return total_value;
}

// Main function
int main() {
  // Initialize the warehouse
  Item warehouse[WAREHOUSE_SIZE];
  init_warehouse(warehouse);

  // Print the warehouse inventory
  print_warehouse(warehouse);

  // Add an item to the warehouse
  Item newItem;
  strcpy(newItem.name, "New Item");
  newItem.weight = 50;
  newItem.quantity = 10;
  add_item(warehouse, newItem);

  // Print the warehouse inventory
  print_warehouse(warehouse);

  // Remove an item from the warehouse
  remove_item(warehouse, "Item 1");

  // Print the warehouse inventory
  print_warehouse(warehouse);

  // Get the total weight of the warehouse
  int total_weight = get_total_weight(warehouse);
  printf("Total weight: %d\n", total_weight);

  // Get the total value of the warehouse
  int total_value = get_total_value(warehouse);
  printf("Total value: %d\n", total_value);

  return 0;
}