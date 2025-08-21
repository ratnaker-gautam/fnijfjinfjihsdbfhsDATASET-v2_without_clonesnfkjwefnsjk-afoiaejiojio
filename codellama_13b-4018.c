//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 256
#define MAX_ITEMS 100

typedef struct {
  char name[MAX_NAME_LENGTH];
  float price;
  int quantity;
} Item;

typedef struct {
  Item items[MAX_ITEMS];
  int num_items;
} Inventory;

typedef struct {
  char name[MAX_NAME_LENGTH];
  int age;
  char address[MAX_NAME_LENGTH];
  Inventory inventory;
} Customer;

void add_item(Inventory *inventory, char *name, float price, int quantity) {
  if (inventory->num_items >= MAX_ITEMS) {
    printf("Inventory is full.\n");
    return;
  }

  strcpy(inventory->items[inventory->num_items].name, name);
  inventory->items[inventory->num_items].price = price;
  inventory->items[inventory->num_items].quantity = quantity;
  inventory->num_items++;
}

void remove_item(Inventory *inventory, char *name) {
  int i;
  for (i = 0; i < inventory->num_items; i++) {
    if (strcmp(inventory->items[i].name, name) == 0) {
      inventory->items[i] = inventory->items[inventory->num_items - 1];
      inventory->num_items--;
      return;
    }
  }

  printf("Item not found.\n");
}

void print_inventory(Inventory *inventory) {
  int i;
  for (i = 0; i < inventory->num_items; i++) {
    printf("%s (%g)\n", inventory->items[i].name, inventory->items[i].price);
  }
}

void add_customer(Customer *customer, char *name, int age, char *address) {
  strcpy(customer->name, name);
  customer->age = age;
  strcpy(customer->address, address);
}

void print_customer(Customer *customer) {
  printf("%s (%d) %s\n", customer->name, customer->age, customer->address);
}

int main() {
  Inventory inventory;
  inventory.num_items = 0;
  add_item(&inventory, "Apple", 0.50, 5);
  add_item(&inventory, "Banana", 0.25, 10);
  add_item(&inventory, "Orange", 0.35, 15);
  print_inventory(&inventory);

  Customer customer;
  add_customer(&customer, "John", 30, "123 Main St");
  print_customer(&customer);

  remove_item(&inventory, "Banana");
  print_inventory(&inventory);

  return 0;
}