//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
  char name[20];
  float price;
  int quantity;
} Item;

Item items[MAX_ITEMS];

void addItem(char *name, float price, int quantity) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] == '\0') {
      strcpy(items[i].name, name);
      items[i].price = price;
      items[i].quantity = quantity;
      return;
    }
  }

  printf("Error: Item limit reached.\n");
}

void showItems() {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] != '\0') {
      printf("%s - %.2f, Quantity: %d\n", items[i].name, items[i].price, items[i].quantity);
    }
  }
}

int calculateTotal() {
  int total = 0;
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] != '\0') {
      total += items[i].quantity * items[i].price;
    }
  }

  return total;
}

void generateBill() {
  system("cls");
  printf("------------------------------------------------\n");
  printf("C Cafe Billing System\n");
  printf("------------------------------------------------\n");
  showItems();
  printf("Total: $%.2f\n", calculateTotal());
  printf("------------------------------------------------\n");
  printf("Thank you for your visit to C Cafe!\n");
  printf("------------------------------------------------\n");
}

int main() {
  addItem("Coffee", 2.50, 5);
  addItem("Tea", 3.00, 3);
  addItem("Juice", 2.00, 2);

  generateBill();

  return 0;
}