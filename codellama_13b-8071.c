//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 20

typedef struct {
  char name[MAX_NAME_LEN];
  int quantity;
  double price;
} Item;

typedef struct {
  Item items[MAX_ITEMS];
  int num_items;
  double total_cost;
} Warehouse;

void print_item(Item item) {
  printf("Name: %s\n", item.name);
  printf("Quantity: %d\n", item.quantity);
  printf("Price: $%.2f\n", item.price);
}

void print_warehouse(Warehouse warehouse) {
  printf("Warehouse Contents:\n");
  for (int i = 0; i < warehouse.num_items; i++) {
    print_item(warehouse.items[i]);
    printf("\n");
  }
  printf("Total Cost: $%.2f\n", warehouse.total_cost);
}

void add_item(Warehouse *warehouse, Item item) {
  if (warehouse->num_items < MAX_ITEMS) {
    warehouse->items[warehouse->num_items] = item;
    warehouse->num_items++;
  }
}

void remove_item(Warehouse *warehouse, char *name) {
  for (int i = 0; i < warehouse->num_items; i++) {
    if (strcmp(warehouse->items[i].name, name) == 0) {
      warehouse->num_items--;
      for (int j = i; j < warehouse->num_items; j++) {
        warehouse->items[j] = warehouse->items[j + 1];
      }
    }
  }
}

void update_item(Warehouse *warehouse, char *name, int quantity) {
  for (int i = 0; i < warehouse->num_items; i++) {
    if (strcmp(warehouse->items[i].name, name) == 0) {
      warehouse->items[i].quantity = quantity;
      warehouse->total_cost -= warehouse->items[i].price * warehouse->items[i].quantity;
      warehouse->total_cost += warehouse->items[i].price * quantity;
    }
  }
}

int main() {
  Warehouse warehouse;
  warehouse.num_items = 0;
  warehouse.total_cost = 0;

  Item item1;
  strcpy(item1.name, "Apples");
  item1.quantity = 10;
  item1.price = 0.50;
  add_item(&warehouse, item1);

  Item item2;
  strcpy(item2.name, "Bananas");
  item2.quantity = 5;
  item2.price = 0.75;
  add_item(&warehouse, item2);

  Item item3;
  strcpy(item3.name, "Oranges");
  item3.quantity = 15;
  item3.price = 0.25;
  add_item(&warehouse, item3);

  print_warehouse(warehouse);

  remove_item(&warehouse, "Bananas");
  update_item(&warehouse, "Apples", 5);
  update_item(&warehouse, "Oranges", 10);

  print_warehouse(warehouse);

  return 0;
}