//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WAREHOUSE_SIZE 1000
#define MAX_ITEMS 100
#define MAX_STORAGE 10000

typedef struct {
  int id;
  char name[50];
  int quantity;
  int location;
} Item;

typedef struct {
  Item items[MAX_ITEMS];
  int num_items;
} Warehouse;

void init_warehouse(Warehouse *warehouse) {
  warehouse->num_items = 0;
}

void add_item(Warehouse *warehouse, const char *name, int quantity, int location) {
  Item item;
  item.id = warehouse->num_items;
  strcpy(item.name, name);
  item.quantity = quantity;
  item.location = location;
  warehouse->items[warehouse->num_items++] = item;
}

void remove_item(Warehouse *warehouse, int id) {
  for (int i = 0; i < warehouse->num_items; i++) {
    if (warehouse->items[i].id == id) {
      warehouse->items[i] = warehouse->items[--warehouse->num_items];
      break;
    }
  }
}

void move_item(Warehouse *warehouse, int id, int location) {
  for (int i = 0; i < warehouse->num_items; i++) {
    if (warehouse->items[i].id == id) {
      warehouse->items[i].location = location;
      break;
    }
  }
}

void print_warehouse(Warehouse *warehouse) {
  printf("Warehouse (%d items):\n", warehouse->num_items);
  for (int i = 0; i < warehouse->num_items; i++) {
    printf("  %d: %s (%d, %d)\n", warehouse->items[i].id, warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].location);
  }
}

int main() {
  Warehouse warehouse;
  init_warehouse(&warehouse);

  add_item(&warehouse, "Apples", 100, 1);
  add_item(&warehouse, "Bananas", 200, 2);
  add_item(&warehouse, "Oranges", 300, 3);
  add_item(&warehouse, "Chocolates", 400, 4);

  print_warehouse(&warehouse);

  remove_item(&warehouse, 2);
  move_item(&warehouse, 3, 1);

  print_warehouse(&warehouse);

  return 0;
}