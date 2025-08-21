//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 20

typedef struct {
  int id;
  char name[MAX_NAME_LENGTH];
  int quantity;
  float price;
} Item;

Item items[MAX_ITEMS];
int num_items = 0;

void add_item(Item item) {
  if (num_items >= MAX_ITEMS) {
    printf("Error: Warehouse is full!\n");
    return;
  }

  items[num_items++] = item;
}

void remove_item(int id) {
  int i;

  for (i = 0; i < num_items; i++) {
    if (items[i].id == id) {
      items[i] = items[num_items - 1];
      num_items--;
      return;
    }
  }

  printf("Error: Item not found!\n");
}

void update_item(int id, Item item) {
  int i;

  for (i = 0; i < num_items; i++) {
    if (items[i].id == id) {
      items[i] = item;
      return;
    }
  }

  printf("Error: Item not found!\n");
}

void print_items() {
  int i;

  printf("Items in warehouse:\n");
  for (i = 0; i < num_items; i++) {
    printf("%d: %s (%d, %.2f)\n", items[i].id, items[i].name, items[i].quantity, items[i].price);
  }
}

int main() {
  Item item1 = {1, "Apple", 10, 0.50};
  Item item2 = {2, "Banana", 20, 0.75};
  Item item3 = {3, "Orange", 30, 1.00};

  add_item(item1);
  add_item(item2);
  add_item(item3);

  print_items();

  remove_item(2);

  print_items();

  Item item4 = {2, "Grapes", 40, 1.25};

  update_item(2, item4);

  print_items();

  return 0;
}