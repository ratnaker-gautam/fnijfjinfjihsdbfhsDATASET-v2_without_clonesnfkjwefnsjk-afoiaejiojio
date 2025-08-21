//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
  char name[50];
  int quantity;
  float price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].quantity == 0) {
      strcpy(items[i].name, item.name);
      items[i].quantity = item.quantity;
      items[i].price = item.price;
      return;
    }
  }

  printf("Error: Inventory is full.\n");
}

void updateItem(Item item) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, item.name) == 0) {
      items[i].quantity = item.quantity;
      items[i].price = item.price;
      return;
    }
  }

  printf("Error: Item not found.\n");
}

void removeItem(char name) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, name) == 0) {
      items[i].quantity = 0;
      return;
    }
  }

  printf("Error: Item not found.\n");
}

void displayItems() {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].quantity > 0) {
      printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
  }
}

int main() {
  Item item1 = {"Apple", 10, 1.20};
  addItem(item1);

  Item item2 = {"Banana", 5, 0.80};
  addItem(item2);

  updateItem(item1);
  item1.quantity = 15;

  removeItem("Banana");

  displayItems();

  return 0;
}