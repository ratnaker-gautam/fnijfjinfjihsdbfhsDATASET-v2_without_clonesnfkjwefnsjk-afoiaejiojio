//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

typedef struct Product {
  char name[50];
  int quantity;
  double price;
} Product;

Product products[MAX_PRODUCTS];

void initializeProducts() {
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    products[i].quantity = 0;
  }
}

void addProduct(char name, int quantity, double price) {
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    if (products[i].quantity == 0) {
      strcpy(products[i].name, name);
      products[i].quantity = quantity;
      products[i].price = price;
      return;
    }
  }

  printf("Error: Inventory is full.\n");
}

void updateQuantity(char name, int quantity) {
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    if (strcmp(products[i].name, name) == 0) {
      products[i].quantity = quantity;
      return;
    }
  }

  printf("Error: Product not found.\n");
}

double calculateTotalCost() {
  double totalCost = 0.0;
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    totalCost += products[i].quantity * products[i].price;
  }
  return totalCost;
}

int main() {
  initializeProducts();

  addProduct("Product A", 10, 20.0);
  addProduct("Product B", 20, 15.0);
  addProduct("Product C", 15, 25.0);

  updateQuantity("Product A", 12);

  double totalCost = calculateTotalCost();

  printf("Total cost: $%.2lf\n", totalCost);

  return 0;
}