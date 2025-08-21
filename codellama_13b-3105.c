//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define constants
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 20
#define MAX_DESCRIPTION_LENGTH 50
#define MAX_INVENTORY 1000

// Define data structures
typedef struct {
  char name[MAX_NAME_LENGTH];
  char description[MAX_DESCRIPTION_LENGTH];
  int quantity;
} Item;

typedef struct {
  Item items[MAX_ITEMS];
  int count;
} Inventory;

// Function declarations
void displayInventory(Inventory* inventory);
void addItem(Inventory* inventory, char* name, char* description, int quantity);
void removeItem(Inventory* inventory, char* name);
void updateQuantity(Inventory* inventory, char* name, int quantity);

// Main program
int main() {
  Inventory inventory;
  inventory.count = 0;

  // Initialize the inventory with some items
  addItem(&inventory, "Apples", "A sweet and juicy fruit", 100);
  addItem(&inventory, "Bananas", "A sweet and creamy fruit", 50);
  addItem(&inventory, "Oranges", "A sour and juicy fruit", 200);
  addItem(&inventory, "Milk", "A white liquid produced by mammals", 1000);
  addItem(&inventory, "Bread", "A staple food made from flour, water, yeast, and salt", 500);

  // Display the current inventory
  displayInventory(&inventory);

  // Update the quantity of an item
  updateQuantity(&inventory, "Milk", 800);

  // Remove an item
  removeItem(&inventory, "Bread");

  // Display the updated inventory
  displayInventory(&inventory);

  return 0;
}

// Function definitions
void displayInventory(Inventory* inventory) {
  printf("Inventory:\n");
  for (int i = 0; i < inventory->count; i++) {
    Item* item = &inventory->items[i];
    printf("%s (%s): %d\n", item->name, item->description, item->quantity);
  }
}

void addItem(Inventory* inventory, char* name, char* description, int quantity) {
  if (inventory->count >= MAX_ITEMS) {
    printf("Inventory is full. Unable to add item.\n");
    return;
  }

  Item* item = &inventory->items[inventory->count];
  strcpy(item->name, name);
  strcpy(item->description, description);
  item->quantity = quantity;
  inventory->count++;
}

void removeItem(Inventory* inventory, char* name) {
  for (int i = 0; i < inventory->count; i++) {
    Item* item = &inventory->items[i];
    if (strcmp(item->name, name) == 0) {
      // Remove the item from the inventory
      for (int j = i; j < inventory->count - 1; j++) {
        inventory->items[j] = inventory->items[j + 1];
      }
      inventory->count--;
      return;
    }
  }

  printf("Item %s not found in inventory.\n", name);
}

void updateQuantity(Inventory* inventory, char* name, int quantity) {
  for (int i = 0; i < inventory->count; i++) {
    Item* item = &inventory->items[i];
    if (strcmp(item->name, name) == 0) {
      item->quantity = quantity;
      return;
    }
  }

  printf("Item %s not found in inventory.\n", name);
}