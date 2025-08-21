//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
  char name[20];
  float price;
  int quantity;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] == '\0') {
      items[i] = item;
      return;
    }
  }
  printf("Error: Item list full!\n");
}

void printItems() {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] != '\0') {
      printf("%s - %.2f x %d\n", items[i].name, items[i].price, items[i].quantity);
    }
  }
}

void calculateTotal(float *total) {
  *total = 0;
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] != '\0') {
      *total += items[i].price * items[i].quantity;
    }
  }
}

int main() {
  Item item1 = {"Coffee", 5.0, 2};
  addItem(item1);

  Item item2 = {"Tea", 3.0, 3};
  addItem(item2);

  Item item3 = {"Juice", 4.0, 1};
  addItem(item3);

  printItems();

  float total = 0;
  calculateTotal(&total);

  printf("Total: %.2f\n", total);

  return 0;
}