//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ITEM_NAME_LEN 30
#define MAX_ITEM_DESC_LEN 50

typedef struct {
  char name[MAX_ITEM_NAME_LEN];
  char desc[MAX_ITEM_DESC_LEN];
  int quantity;
} Item;

typedef struct {
  Item items[MAX_ITEMS];
  int num_items;
} Warehouse;

void add_item(Warehouse *warehouse, char *name, char *desc, int quantity) {
  if (warehouse->num_items == MAX_ITEMS) {
    printf("Warehouse is full, cannot add item\n");
    return;
  }
  strcpy(warehouse->items[warehouse->num_items].name, name);
  strcpy(warehouse->items[warehouse->num_items].desc, desc);
  warehouse->items[warehouse->num_items].quantity = quantity;
  warehouse->num_items++;
}

void remove_item(Warehouse *warehouse, char *name) {
  int i;
  for (i = 0; i < warehouse->num_items; i++) {
    if (strcmp(warehouse->items[i].name, name) == 0) {
      warehouse->items[i] = warehouse->items[warehouse->num_items - 1];
      warehouse->num_items--;
      return;
    }
  }
  printf("Item not found\n");
}

void print_inventory(Warehouse *warehouse) {
  int i;
  printf("Inventory:\n");
  for (i = 0; i < warehouse->num_items; i++) {
    printf("%s (%s): %d\n", warehouse->items[i].name, warehouse->items[i].desc, warehouse->items[i].quantity);
  }
}

int main() {
  Warehouse warehouse = {0};
  add_item(&warehouse, "Apples", "Red delicious", 50);
  add_item(&warehouse, "Bananas", "Yellow", 100);
  add_item(&warehouse, "Oranges", "Navel", 25);
  remove_item(&warehouse, "Oranges");
  print_inventory(&warehouse);
  return 0;
}