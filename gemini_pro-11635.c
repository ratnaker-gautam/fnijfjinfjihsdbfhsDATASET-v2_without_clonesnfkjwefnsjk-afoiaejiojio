//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

typedef struct {
  int id;
  char name[MAX_NAME_LENGTH];
  char description[MAX_DESCRIPTION_LENGTH];
  int quantity;
  float price;
} Item;

Item inventory[MAX_ITEMS];
int num_items = 0;

void add_item(Item item) {
  if (num_items < MAX_ITEMS) {
    inventory[num_items] = item;
    num_items++;
  } else {
    printf("Error: Inventory is full.\n");
  }
}

void remove_item(int id) {
  for (int i = 0; i < num_items; i++) {
    if (inventory[i].id == id) {
      for (int j = i; j < num_items - 1; j++) {
        inventory[j] = inventory[j + 1];
      }
      num_items--;
      return;
    }
  }
  printf("Error: Item not found.\n");
}

void update_item(Item item) {
  for (int i = 0; i < num_items; i++) {
    if (inventory[i].id == item.id) {
      inventory[i] = item;
      return;
    }
  }
  printf("Error: Item not found.\n");
}

void print_inventory() {
  printf("Inventory:\n");
  for (int i = 0; i < num_items; i++) {
    printf("Item %d:\n", inventory[i].id);
    printf("  Name: %s\n", inventory[i].name);
    printf("  Description: %s\n", inventory[i].description);
    printf("  Quantity: %d\n", inventory[i].quantity);
    printf("  Price: %.2f\n", inventory[i].price);
    printf("\n");
  }
}

int main() {
  Item item1 = {1, "Item 1", "This is item 1.", 10, 10.00};
  Item item2 = {2, "Item 2", "This is item 2.", 20, 20.00};
  Item item3 = {3, "Item 3", "This is item 3.", 30, 30.00};

  add_item(item1);
  add_item(item2);
  add_item(item3);

  print_inventory();

  remove_item(2);

  print_inventory();

  item1.quantity = 15;

  update_item(item1);

  print_inventory();

  return 0;
}