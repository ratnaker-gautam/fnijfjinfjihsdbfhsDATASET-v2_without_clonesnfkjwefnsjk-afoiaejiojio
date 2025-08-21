//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
  char name[50];
  int quantity;
  double price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] == '\0') {
      items[i] = item;
      return;
    }
  }

  printf("Error: Inventory is full.\n");
}

void updateItemQuantity(char* name, int quantity) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, name) == 0) {
      items[i].quantity = quantity;
      return;
    }
  }

  printf("Error: Item not found.\n");
}

void getItemQuantity(char* name) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, name) == 0) {
      printf("Quantity: %d\n", items[i].quantity);
      return;
    }
  }

  printf("Error: Item not found.\n");
}

int main() {
  Item item1 = {"Item 1", 10, 10.0};
  addItem(item1);

  Item item2 = {"Item 2", 5, 20.0};
  addItem(item2);

  updateItemQuantity("Item 1", 15);

  getItemQuantity("Item 2");

  return 0;
}