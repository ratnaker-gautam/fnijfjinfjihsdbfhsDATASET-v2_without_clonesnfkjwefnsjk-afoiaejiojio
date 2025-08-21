//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: Ada Lovelace
// Warehouse Management System
// Ada Lovelace style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures
typedef struct {
  char name[256];
  int quantity;
  float price;
} Product;

typedef struct {
  int id;
  char name[256];
  float price;
} Order;

// Functions
void printProduct(Product product) {
  printf("Product Name: %s\n", product.name);
  printf("Quantity: %d\n", product.quantity);
  printf("Price: $%.2f\n", product.price);
}

void printOrder(Order order) {
  printf("Order ID: %d\n", order.id);
  printf("Order Name: %s\n", order.name);
  printf("Price: $%.2f\n", order.price);
}

// Main
int main() {
  // Initialize products
  Product products[] = {
    {"Apples", 10, 2.50},
    {"Bananas", 5, 1.50},
    {"Oranges", 15, 3.00}
  };

  // Initialize orders
  Order orders[] = {
    {1, "Apples", 2.50},
    {2, "Bananas", 1.50},
    {3, "Oranges", 3.00}
  };

  // Print products
  for (int i = 0; i < sizeof(products) / sizeof(products[0]); i++) {
    printProduct(products[i]);
  }

  // Print orders
  for (int i = 0; i < sizeof(orders) / sizeof(orders[0]); i++) {
    printOrder(orders[i]);
  }

  return 0;
}