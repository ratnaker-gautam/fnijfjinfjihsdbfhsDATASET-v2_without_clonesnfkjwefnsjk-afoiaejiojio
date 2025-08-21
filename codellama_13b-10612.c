//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: retro
/*
 * Warehouse Management System
 *
 * A retro-style example program in C.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants
#define MAX_ITEMS 100
#define MAX_LENGTH 100

// Define structs
typedef struct {
  char name[MAX_LENGTH];
  int quantity;
  float price;
} Item;

typedef struct {
  char name[MAX_LENGTH];
  int quantity;
} Order;

// Define functions
void addItem(Item* item, char* name, int quantity, float price) {
  strcpy(item->name, name);
  item->quantity = quantity;
  item->price = price;
}

void printItem(Item* item) {
  printf("%s - %d units, $%.2f each\n", item->name, item->quantity, item->price);
}

void addOrder(Order* order, char* name, int quantity) {
  strcpy(order->name, name);
  order->quantity = quantity;
}

void printOrder(Order* order) {
  printf("%s - %d units\n", order->name, order->quantity);
}

// Define variables
Item items[MAX_ITEMS];
Order orders[MAX_ITEMS];

int main() {
  // Add items
  addItem(&items[0], "Pencils", 100, 1.00);
  addItem(&items[1], "Pens", 50, 2.00);
  addItem(&items[2], "Notebooks", 20, 10.00);
  addItem(&items[3], "Erasers", 50, 0.50);
  addItem(&items[4], "Rulers", 10, 5.00);
  addItem(&items[5], "Pens with Caps", 25, 3.00);

  // Print items
  for (int i = 0; i < 6; i++) {
    printItem(&items[i]);
  }

  // Add orders
  addOrder(&orders[0], "Pencils", 50);
  addOrder(&orders[1], "Pens", 25);
  addOrder(&orders[2], "Notebooks", 10);
  addOrder(&orders[3], "Erasers", 25);
  addOrder(&orders[4], "Rulers", 5);
  addOrder(&orders[5], "Pens with Caps", 10);

  // Print orders
  for (int i = 0; i < 6; i++) {
    printOrder(&orders[i]);
  }

  return 0;
}