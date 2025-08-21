//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
  char name[20];
  int quantity;
  double price;
} Item;

Item items[MAX_ITEMS];

void manageItems() {
  int i;
  for (i = 0; i < MAX_ITEMS; i++) {
    printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
  }
}

void addItem(char name[], int quantity, double price) {
  int i;
  for (i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] == '\0') {
      strcpy(items[i].name, name);
      items[i].quantity = quantity;
      items[i].price = price;
      return;
    }
  }
  printf("Error: Inventory full.\n");
}

void updateItemQuantity(char name, int quantity) {
  int i;
  for (i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, name) == 0) {
      items[i].quantity = quantity;
      return;
    }
  }
  printf("Error: Item not found.\n");
}

void deleteItem(char name) {
  int i;
  for (i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, name) == 0) {
      items[i].name[0] = '\0';
      items[i].quantity = 0;
      items[i].price = 0.0;
      return;
    }
  }
  printf("Error: Item not found.\n");
}

int main() {
  addItem("Apple", 10, 1.2);
  addItem("Orange", 5, 0.8);
  addItem("Banana", 7, 0.9);
  manageItems();

  updateItemQuantity("Apple", 15);
  deleteItem("Orange");
  manageItems();

  return 0;
}