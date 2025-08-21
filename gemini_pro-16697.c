//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the warehouse.
#define MAX_ITEMS 100

// Define the maximum length of an item name.
#define MAX_NAME_LENGTH 50

// Define the structure of an item in the warehouse.
typedef struct item {
  char name[MAX_NAME_LENGTH];
  int quantity;
  float price;
} item;

// Declare the array of items in the warehouse.
item warehouse[MAX_ITEMS];

// Declare the number of items in the warehouse.
int num_items = 0;

// Function to add an item to the warehouse.
void add_item(char *name, int quantity, float price) {
  // Check if the warehouse is full.
  if (num_items == MAX_ITEMS) {
    printf("The warehouse is full! Cannot add more items.\n");
    return;
  }

  // Find the first empty slot in the warehouse.
  int i;
  for (i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(warehouse[i].name, "") == 0) {
      break;
    }
  }

  // If there is no empty slot, then print an error message.
  if (i == MAX_ITEMS) {
    printf("The warehouse is full! Cannot add more items.\n");
    return;
  }

  // Copy the item's data into the warehouse.
  strcpy(warehouse[i].name, name);
  warehouse[i].quantity = quantity;
  warehouse[i].price = price;

  // Increment the number of items in the warehouse.
  num_items++;
}

// Function to remove an item from the warehouse.
void remove_item(char *name) {
  // Find the item in the warehouse.
  int i;
  for (i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(warehouse[i].name, name) == 0) {
      break;
    }
  }

  // If the item is not found, then print an error message.
  if (i == MAX_ITEMS) {
    printf("The item %s is not in the warehouse.\n", name);
    return;
  }

  // Remove the item from the warehouse.
  strcpy(warehouse[i].name, "");
  warehouse[i].quantity = 0;
  warehouse[i].price = 0.0;

  // Decrement the number of items in the warehouse.
  num_items--;
}

// Function to print the warehouse inventory.
void print_inventory() {
  printf("Warehouse Inventory:\n");
  printf("--------------------\n");
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(warehouse[i].name, "") != 0) {
      printf("%s (%d, $%.2f)\n", warehouse[i].name, warehouse[i].quantity, warehouse[i].price);
    }
  }
  printf("\n");
}

// Function to get the total value of the inventory.
float get_total_value() {
  float total_value = 0.0;
  for (int i = 0; i < MAX_ITEMS; i++) {
    total_value += warehouse[i].quantity * warehouse[i].price;
  }
  return total_value;
}

// Function to get the most expensive item in the warehouse.
char *get_most_expensive_item() {
  char *most_expensive_item = NULL;
  float highest_price = 0.0;
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(warehouse[i].name, "") != 0 && warehouse[i].price > highest_price) {
      most_expensive_item = warehouse[i].name;
      highest_price = warehouse[i].price;
    }
  }
  return most_expensive_item;
}

// Function to get the least expensive item in the warehouse.
char *get_least_expensive_item() {
  char *least_expensive_item = NULL;
  float lowest_price = 0.0;
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(warehouse[i].name, "") != 0 && warehouse[i].price < lowest_price) {
      least_expensive_item = warehouse[i].name;
      lowest_price = warehouse[i].price;
    }
  }
  return least_expensive_item;
}

// Function to get the total quantity of items in the warehouse.
int get_total_quantity() {
  int total_quantity = 0;
  for (int i = 0; i < MAX_ITEMS; i++) {
    total_quantity += warehouse[i].quantity;
  }
  return total_quantity;
}

// Main function.
int main() {
  // Add some items to the warehouse.
  add_item("Apples", 10, 1.0);
  add_item("Oranges", 5, 1.5);
  add_item("Bananas", 15, 2.0);
  add_item("Grapes", 8, 2.5);
  add_item("Strawberries", 12, 3.0);

  // Print the warehouse inventory.
  print_inventory();

  // Get the total value of the inventory.
  float total_value = get_total_value();
  printf("Total value of the inventory: $%.2f\n", total_value);

  // Get the most expensive item in the warehouse.
  char *most_expensive_item = get_most_expensive_item();
  printf("Most expensive item: %s\n", most_expensive_item);

  // Get the least expensive item in the warehouse.
  char *least_expensive_item = get_least_expensive_item();
  printf("Least expensive item: %s\n", least_expensive_item);

  // Get the total quantity of items in the warehouse.
  int total_quantity = get_total_quantity();
  printf("Total quantity of items: %d\n", total_quantity);

  return 0;
}