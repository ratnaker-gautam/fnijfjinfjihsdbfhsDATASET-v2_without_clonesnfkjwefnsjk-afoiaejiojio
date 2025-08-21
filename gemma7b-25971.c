//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
  char name[20];
  int quantity;
  double price;
} Item;

Item items[MAX_ITEMS];

void updateItemQuantity(char *itemName, int quantity) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, itemName) == 0) {
      items[i].quantity = quantity;
      break;
    }
  }
}

void printInventory() {
  printf("Inventory:\n");
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].quantity > 0) {
      printf("%s: %d units @ $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
  }
}

int main() {
  // Initialize the inventory
  for (int i = 0; i < MAX_ITEMS; i++) {
    items[i].quantity = 0;
  }

  // Add items to the inventory
  updateItemQuantity("Apple", 10);
  updateItemQuantity("Banana", 5);
  updateItemQuantity("Orange", 7);

  // Print the inventory
  printInventory();

  // Update the quantity of an item
  updateItemQuantity("Apple", 15);

  // Print the updated inventory
  printInventory();

  return 0;
}