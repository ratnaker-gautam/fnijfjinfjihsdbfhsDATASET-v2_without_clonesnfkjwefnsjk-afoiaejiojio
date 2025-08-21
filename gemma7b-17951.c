//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
  char name[50];
  int quantity;
  float price;
} Item;

Item items[MAX_ITEMS];

void addItem(char *name, int quantity, float price) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] == '\0') {
      strcpy(items[i].name, name);
      items[i].quantity = quantity;
      items[i].price = price;
      return;
    }
  }

  printf("Error: Inventory full.\n");
}

int getItemQuantity(char *name) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, name) == 0) {
      return items[i].quantity;
    }
  }

  return -1;
}

void updateItemQuantity(char *name, int newQuantity) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, name) == 0) {
      items[i].quantity = newQuantity;
      return;
    }
  }

  printf("Error: Item not found.\n");
}

void printInventory() {
  printf("Inventory:\n");
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] != '\0') {
      printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
  }
}

int main() {
  addItem("Apple", 10, 1.20);
  addItem("Banana", 5, 0.80);
  addItem("Orange", 7, 0.90);
  addItem("Grapes", 3, 1.50);

  printInventory();

  updateItemQuantity("Banana", 12);

  printInventory();

  int quantity = getItemQuantity("Orange");
  printf("Quantity of Orange: %d\n", quantity);

  return 0;
}