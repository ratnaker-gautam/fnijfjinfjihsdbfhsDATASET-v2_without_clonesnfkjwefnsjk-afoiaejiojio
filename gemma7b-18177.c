//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
  char name[20];
  int quantity;
  double price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {}
  items[i] = item;
}

int getItemQuantity(char *name) {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {
    if (strcmp(name, items[i].name) == 0) {
      return items[i].quantity;
    }
  }
  return -1;
}

void updateItemQuantity(char *name, int quantity) {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {
    if (strcmp(name, items[i].name) == 0) {
      items[i].quantity = quantity;
    }
  }
}

void printItems() {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {
    printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
  }
}

int main() {
  Item item1 = {"Apple", 10, 1.25};
  addItem(item1);

  Item item2 = {"Banana", 5, 1.50};
  addItem(item2);

  Item item3 = {"Orange", 7, 1.75};
  addItem(item3);

  printItems();

  updateItemQuantity("Apple", 15);

  printItems();

  return 0;
}