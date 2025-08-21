//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
  char name[20];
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

  printf("Error: Item limit reached.\n");
}

void displayItems() {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] != '\0') {
      printf("%s - %d - %.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
  }
}

double calculateTotal(int items_count) {
  double total = 0.0;
  for (int i = 0; i < items_count; i++) {
    total += items[i].quantity * items[i].price;
  }

  return total;
}

int main() {
  Item item1 = {"Coffee", 10, 2.50};
  addItem(item1);

  Item item2 = {"Tea", 5, 3.00};
  addItem(item2);

  Item item3 = {"Juice", 7, 2.00};
  addItem(item3);

  displayItems();

  double total = calculateTotal(3);
  printf("Total: %.2lf\n", total);

  return 0;
}