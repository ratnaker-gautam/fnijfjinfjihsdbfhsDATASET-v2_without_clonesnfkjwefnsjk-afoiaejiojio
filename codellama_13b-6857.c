//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: scientific
// Warehouse Management System in C

#include <stdio.h>
#include <stdlib.h>

// Struct to represent an item in the warehouse
struct Item {
  int id;
  char name[100];
  int quantity;
  float price;
};

// Function to add a new item to the warehouse
void addItem(struct Item *item, int id, char name[], int quantity, float price) {
  item->id = id;
  strcpy(item->name, name);
  item->quantity = quantity;
  item->price = price;
}

// Function to print the inventory of the warehouse
void printInventory(struct Item *items, int numItems) {
  printf("Inventory: \n");
  for (int i = 0; i < numItems; i++) {
    printf("  Item %d: %s (%d units, $%.2f per unit)\n", items[i].id, items[i].name, items[i].quantity, items[i].price);
  }
}

// Function to update the quantity of an item in the warehouse
void updateQuantity(struct Item *item, int quantity) {
  item->quantity = quantity;
}

// Function to calculate the total cost of the inventory
float totalCost(struct Item *items, int numItems) {
  float total = 0.0;
  for (int i = 0; i < numItems; i++) {
    total += items[i].quantity * items[i].price;
  }
  return total;
}

int main() {
  // Create an array of items in the warehouse
  struct Item items[100];
  int numItems = 0;

  // Add some items to the warehouse
  addItem(&items[numItems], 1, "Apples", 5, 2.5);
  numItems++;
  addItem(&items[numItems], 2, "Bananas", 10, 1.5);
  numItems++;
  addItem(&items[numItems], 3, "Oranges", 3, 3.5);
  numItems++;

  // Print the inventory
  printInventory(items, numItems);

  // Update the quantity of one item
  updateQuantity(&items[1], 15);

  // Print the updated inventory
  printInventory(items, numItems);

  // Calculate the total cost of the inventory
  float total = totalCost(items, numItems);
  printf("Total cost: $%.2f\n", total);

  return 0;
}