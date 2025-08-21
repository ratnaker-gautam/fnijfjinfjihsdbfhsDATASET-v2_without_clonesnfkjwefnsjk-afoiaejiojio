//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ITEMS 100

typedef struct Item {
  char name[20];
  int quantity;
  double price;
} Item;

Item items[MAX_ITEMS];

void addItem(char *name, int quantity, double price) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] == '\0') {
      strcpy(items[i].name, name);
      items[i].quantity = quantity;
      items[i].price = price;
      return;
    }
  }

  printf("Error: Warehouse is full!\n");
}

void updateItemQuantity(char *name, int quantity) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, name) == 0) {
      items[i].quantity = quantity;
      return;
    }
  }

  printf("Error: Item not found!\n");
}

void removeItem(char *name) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, name) == 0) {
      items[i].name[0] = '\0';
      items[i].quantity = 0;
      items[i].price = 0.0;
      return;
    }
  }

  printf("Error: Item not found!\n");
}

int main() {
  addItem("Apple", 10, 1.20);
  addItem("Banana", 20, 1.50);
  addItem("Orange", 15, 1.80);

  updateItemQuantity("Apple", 12);

  removeItem("Banana");

  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] != '\0') {
      printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
  }

  return 0;
}