//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
  printf("Error: Item limit exceeded.\n");
}

void displayItems() {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] != '\0') {
      printf("%s - %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
  }
}

int calculateTotal(int quantity) {
  int total = 0;
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, "Coffee") == 0) {
      total += items[i].quantity * quantity;
    }
  }
  return total;
}

void generateBill() {
  int totalQuantity = calculateTotal(1);
  printf("Bill:\n");
  printf("Items:\n");
  displayItems();
  printf("Total Quantity: %d\n", totalQuantity);
  printf("Total Cost: $%.2f\n", totalQuantity * items[0].price);
  printf("Thank you for your visit!\n");
}

int main() {
  addItem("Coffee", 5, 2.50);
  addItem("Tea", 2, 3.00);
  addItem("Juice", 3, 1.50);

  generateBill();

  return 0;
}