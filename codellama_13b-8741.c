//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: brave
// Warehouse Management System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define constants
#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 100
#define MAX_SUPPLIERS 10

// Define structs
typedef struct {
  char name[MAX_NAME_LEN];
  char description[MAX_DESC_LEN];
  int quantity;
  float price;
} Item;

typedef struct {
  char name[MAX_NAME_LEN];
  char address[MAX_DESC_LEN];
  char contact[MAX_DESC_LEN];
} Supplier;

typedef struct {
  Item items[MAX_ITEMS];
  Supplier suppliers[MAX_SUPPLIERS];
  int num_items;
  int num_suppliers;
} Warehouse;

// Define functions
void init_warehouse(Warehouse *warehouse) {
  warehouse->num_items = 0;
  warehouse->num_suppliers = 0;
}

void add_item(Warehouse *warehouse, Item item) {
  if (warehouse->num_items < MAX_ITEMS) {
    warehouse->items[warehouse->num_items++] = item;
  }
}

void add_supplier(Warehouse *warehouse, Supplier supplier) {
  if (warehouse->num_suppliers < MAX_SUPPLIERS) {
    warehouse->suppliers[warehouse->num_suppliers++] = supplier;
  }
}

void print_item(Item item) {
  printf("Item: %s\n", item.name);
  printf("Description: %s\n", item.description);
  printf("Quantity: %d\n", item.quantity);
  printf("Price: %.2f\n", item.price);
}

void print_supplier(Supplier supplier) {
  printf("Supplier: %s\n", supplier.name);
  printf("Address: %s\n", supplier.address);
  printf("Contact: %s\n", supplier.contact);
}

void print_warehouse(Warehouse warehouse) {
  printf("Warehouse:\n");
  for (int i = 0; i < warehouse.num_items; i++) {
    print_item(warehouse.items[i]);
  }
  printf("\n");
  for (int i = 0; i < warehouse.num_suppliers; i++) {
    print_supplier(warehouse.suppliers[i]);
  }
}

int main() {
  Warehouse warehouse;
  init_warehouse(&warehouse);

  Item item1 = {"Apples", "Fresh, juicy apples", 100, 2.50};
  add_item(&warehouse, item1);

  Item item2 = {"Bananas", "Plump, yellow bananas", 50, 1.50};
  add_item(&warehouse, item2);

  Supplier supplier1 = {"John's Fruit Stand", "123 Main St", "555-1234"};
  add_supplier(&warehouse, supplier1);

  Supplier supplier2 = {"Jane's Produce", "456 Elm St", "555-5678"};
  add_supplier(&warehouse, supplier2);

  print_warehouse(warehouse);

  return 0;
}