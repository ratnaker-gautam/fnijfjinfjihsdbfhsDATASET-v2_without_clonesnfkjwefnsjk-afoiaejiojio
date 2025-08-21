//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>

#define SERVER_PORT 8080
#define MAX_ITEMS 100

typedef struct Item {
  char name[50];
  int quantity;
  float price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] == '\0') {
      items[i] = item;
      break;
    }
  }
}

void updateItemQuantity(char *name, int quantity) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, name) == 0) {
      items[i].quantity = quantity;
      break;
    }
  }
}

void getItemQuantity(char *name, int *quantity) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, name) == 0) {
      *quantity = items[i].quantity;
      break;
    }
  }
}

int main() {
  Item item1 = {"Item 1", 10, 10.0};
  addItem(item1);

  Item item2 = {"Item 2", 20, 20.0};
  addItem(item2);

  int quantity;
  getItemQuantity("Item 1", &quantity);
  printf("Quantity of Item 1: %d\n", quantity);

  updateItemQuantity("Item 2", 30);
  getItemQuantity("Item 2", &quantity);
  printf("Quantity of Item 2 after update: %d\n", quantity);

  return 0;
}