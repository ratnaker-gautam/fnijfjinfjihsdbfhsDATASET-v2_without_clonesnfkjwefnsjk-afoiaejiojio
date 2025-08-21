//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: beginner-friendly
/*
 * Warehouse Management System
 * A beginner-friendly example program in C
 */

#include <stdio.h>
#include <stdlib.h>

// Structures
typedef struct {
  char name[50];
  int quantity;
  double price;
} Product;

typedef struct {
  char name[50];
  int quantity;
  double price;
  int order;
} Order;

// Function prototypes
void printProducts(Product *products, int n);
void printOrders(Order *orders, int n);
void updateStock(Product *products, int n, Order *orders, int m);

// Main function
int main() {
  Product products[] = {
    {"Apple", 10, 10.00},
    {"Banana", 5, 5.00},
    {"Orange", 8, 8.00},
    {"Grapes", 12, 10.00},
    {"Cherry", 15, 12.00},
    {"Melon", 20, 15.00}
  };

  Order orders[] = {
    {"Apple", 2, 10.00, 1},
    {"Banana", 1, 5.00, 2},
    {"Orange", 4, 8.00, 3},
    {"Grapes", 6, 10.00, 4},
    {"Cherry", 3, 12.00, 5},
    {"Melon", 10, 15.00, 6}
  };

  int n = sizeof(products) / sizeof(Product);
  int m = sizeof(orders) / sizeof(Order);

  printProducts(products, n);
  printOrders(orders, m);
  updateStock(products, n, orders, m);

  return 0;
}

// Function definitions
void printProducts(Product *products, int n) {
  printf("Product List:\n");
  for (int i = 0; i < n; i++) {
    printf("%s: %d (%0.2f)\n", products[i].name, products[i].quantity, products[i].price);
  }
}

void printOrders(Order *orders, int n) {
  printf("Order List:\n");
  for (int i = 0; i < n; i++) {
    printf("%s: %d (%0.2f) (Order %d)\n", orders[i].name, orders[i].quantity, orders[i].price, orders[i].order);
  }
}

void updateStock(Product *products, int n, Order *orders, int m) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (strcmp(products[i].name, orders[j].name) == 0) {
        products[i].quantity -= orders[j].quantity;
      }
    }
  }

  printf("Updated Stock:\n");
  for (int i = 0; i < n; i++) {
    printf("%s: %d (%0.2f)\n", products[i].name, products[i].quantity, products[i].price);
  }
}