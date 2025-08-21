//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
  char name[20];
  int quantity;
  float price;
} Item;

Item items[MAX_ITEMS];

void initializeItems() {
  for (int i = 0; i < MAX_ITEMS; i++) {
    items[i].name[0] = '\0';
    items[i].quantity = 0;
    items[i].price = 0.0f;
  }
}

void addItem(char name, int quantity, float price) {
  for (int i = 0; items[i].name[0] != '\0'; i++) {
    if (strcmp(name, items[i].name) == 0) {
      items[i].quantity += quantity;
      return;
    }
  }

  // Item not found, add a new item
  for (int i = 0; items[i].name[0] != '\0'; i++) {
    if (items[i].name[0] == '\0') {
      strcpy(items[i].name, name);
      items[i].quantity = quantity;
      items[i].price = price;
      return;
    }
  }

  // Should not reach here, but handle error for full inventory
  printf("Error: Inventory full!\n");
}

void showItems() {
  for (int i = 0; items[i].name[0] != '\0'; i++) {
    printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
  }
}

int main() {
  initializeItems();

  addItem("Apple", 10, 1.20f);
  addItem("Banana", 5, 0.80f);
  addItem("Orange", 7, 0.90f);

  showItems();

  return 0;
}