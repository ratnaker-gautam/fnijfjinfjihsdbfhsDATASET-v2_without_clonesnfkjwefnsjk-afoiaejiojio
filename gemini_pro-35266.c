//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: retro
/* Retro Warehouse Management System */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Item structure */
typedef struct {
  char name[20];
  int quantity;
  float price;
} Item;

/* Warehouse structure */
typedef struct {
  Item items[100];
  int count;
} Warehouse;

/* Function prototypes */
void add_item(Warehouse *warehouse, Item item);
void remove_item(Warehouse *warehouse, char *name);
void print_warehouse(Warehouse warehouse);

/* Main program */
int main() {
  /* Create a warehouse */
  Warehouse warehouse;
  warehouse.count = 0;

  /* Add some items to the warehouse */
  add_item(&warehouse, (Item){"Apples", 10, 1.0});
  add_item(&warehouse, (Item){"Oranges", 5, 1.5});
  add_item(&warehouse, (Item){"Bananas", 15, 2.0});

  /* Print the warehouse */
  print_warehouse(warehouse);

  /* Remove an item from the warehouse */
  remove_item(&warehouse, "Oranges");

  /* Print the warehouse again */
  print_warehouse(warehouse);

  return 0;
}

/* Function to add an item to the warehouse */
void add_item(Warehouse *warehouse, Item item) {
  warehouse->items[warehouse->count] = item;
  warehouse->count++;
}

/* Function to remove an item from the warehouse */
void remove_item(Warehouse *warehouse, char *name) {
  for (int i = 0; i < warehouse->count; i++) {
    if (strcmp(warehouse->items[i].name, name) == 0) {
      for (int j = i; j < warehouse->count - 1; j++) {
        warehouse->items[j] = warehouse->items[j + 1];
      }
      warehouse->count--;
      return;
    }
  }
}

/* Function to print the warehouse */
void print_warehouse(Warehouse warehouse) {
  printf("Warehouse:\n");
  for (int i = 0; i < warehouse.count; i++) {
    printf("  %s %d %.2f\n", warehouse.items[i].name, warehouse.items[i].quantity, warehouse.items[i].price);
  }
}