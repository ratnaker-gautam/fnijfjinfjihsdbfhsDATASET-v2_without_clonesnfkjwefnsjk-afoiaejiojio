//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: lively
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

void addItem(char name, int quantity, double price) {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {}
  items[i].name[0] = '\0';
  strcpy(items[i].name, name);
  items[i].quantity = quantity;
  items[i].price = price;
}

void updateItemQuantity(char name, int newQuantity) {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {
    if (strcmp(items[i].name, name) == 0) {
      items[i].quantity = newQuantity;
      return;
    }
  }

  printf("Item not found.\n");
}

double calculateTotalCost() {
  double totalCost = 0;
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {
    totalCost += items[i].quantity * items[i].price;
  }
  return totalCost;
}

void printItems() {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {
    printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
  }
}

int main() {
  addItem("Apple", 10, 1.20);
  addItem("Banana", 5, 1.50);
  addItem("Orange", 7, 1.80);

  updateItemQuantity("Apple", 15);

  printItems();

  double totalCost = calculateTotalCost();
  printf("Total cost: $%.2lf\n", totalCost);

  return 0;
}