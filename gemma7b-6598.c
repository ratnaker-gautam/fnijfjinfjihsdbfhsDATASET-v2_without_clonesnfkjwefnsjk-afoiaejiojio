//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
  char name[20];
  int quantity;
  float price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name[], int quantity, float price) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] == '\0') {
      strcpy(items[i].name, name);
      items[i].quantity = quantity;
      items[i].price = price;
      return;
    }
  }

  printf("Error: Item limit reached.\n");
}

void displayItems() {
  for (int i = 0; items[i].name[0] != '\0'; i++) {
    printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
  }
}

void calculateTotal(float total) {
  total = 0.0f;
  for (int i = 0; items[i].name[0] != '\0'; i++) {
    total += items[i].quantity * items[i].price;
  }

  printf("Total: %.2f\n", total);
}

int main() {
  addItem("Coffee", 5, 2.50);
  addItem("Tea", 2, 3.00);
  addItem("Juice", 3, 1.50);

  displayItems();

  float total = 0.0f;
  calculateTotal(total);

  return 0;
}