//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 30
#define MAX_DESCRIPTION_LEN 100
#define MAX_QUANTITY 1000

typedef struct {
  char name[MAX_NAME_LEN];
  char description[MAX_DESCRIPTION_LEN];
  int quantity;
} Item;

Item warehouse[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, char *description, int quantity) {
  if (num_items == MAX_ITEMS) {
    printf("Warehouse is full!\n");
    return;
  }

  strcpy(warehouse[num_items].name, name);
  strcpy(warehouse[num_items].description, description);
  warehouse[num_items].quantity = quantity;

  num_items++;
}

void remove_item(char *name) {
  int i;

  for (i = 0; i < num_items; i++) {
    if (strcmp(warehouse[i].name, name) == 0) {
      warehouse[i] = warehouse[num_items - 1];
      num_items--;
      return;
    }
  }

  printf("Item not found!\n");
}

void print_inventory() {
  int i;

  printf("Inventory:\n");

  for (i = 0; i < num_items; i++) {
    printf("%s: %s (%d)\n", warehouse[i].name, warehouse[i].description, warehouse[i].quantity);
  }
}

int main() {
  add_item("Water", "Purified water", 100);
  add_item("Food", "Canned goods", 50);
  add_item("Medical supplies", "First aid kits and bandages", 25);
  add_item("Ammunition", "Bullets and shells", 10);
  add_item("Tools", "Wrenches, hammers, and screwdrivers", 15);

  print_inventory();

  remove_item("Food");

  print_inventory();

  return 0;
}