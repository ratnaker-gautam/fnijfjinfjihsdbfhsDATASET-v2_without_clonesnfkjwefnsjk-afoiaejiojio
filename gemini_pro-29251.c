//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
  int id;
  char name[MAX_NAME_LENGTH];
  int quantity;
  float price;
} Item;

typedef struct {
  int num_items;
  Item items[MAX_ITEMS];
} Warehouse;

void add_item(Warehouse *warehouse, Item *item) {
  if (warehouse->num_items < MAX_ITEMS) {
    warehouse->items[warehouse->num_items++] = *item;
  }
}

void remove_item(Warehouse *warehouse, int id) {
  for (int i = 0; i < warehouse->num_items; i++) {
    if (warehouse->items[i].id == id) {
      warehouse->items[i] = warehouse->items[warehouse->num_items - 1];
      warehouse->num_items--;
      break;
    }
  }
}

void update_item(Warehouse *warehouse, Item *item) {
  for (int i = 0; i < warehouse->num_items; i++) {
    if (warehouse->items[i].id == item->id) {
      warehouse->items[i] = *item;
      break;
    }
  }
}

void print_warehouse(Warehouse *warehouse) {
  printf("ID\tName\t\tQuantity\tPrice\n");
  for (int i = 0; i < warehouse->num_items; i++) {
    printf("%d\t%-15s\t%d\t\t%.2f\n",
           warehouse->items[i].id,
           warehouse->items[i].name,
           warehouse->items[i].quantity,
           warehouse->items[i].price);
  }
}

int main() {
  // Initialize the warehouse
  Warehouse warehouse = {0};

  // Add some items to the warehouse
  Item item1 = {1, "Apple", 10, 0.50};
  add_item(&warehouse, &item1);
  Item item2 = {2, "Orange", 15, 0.75};
  add_item(&warehouse, &item2);
  Item item3 = {3, "Banana", 20, 1.00};
  add_item(&warehouse, &item3);

  // Print the warehouse
  print_warehouse(&warehouse);

  // Remove an item from the warehouse
  remove_item(&warehouse, 2);

  // Update an item in the warehouse
  Item item4 = {1, "Apple", 15, 0.60};
  update_item(&warehouse, &item4);

  // Print the warehouse again
  print_warehouse(&warehouse);

  return 0;
}