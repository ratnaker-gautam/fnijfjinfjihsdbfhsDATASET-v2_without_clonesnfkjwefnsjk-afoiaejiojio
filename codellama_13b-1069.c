//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: introspective
// Warehouse Management System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Structs
typedef struct {
  char name[32];
  int quantity;
  float price;
} Product;

typedef struct {
  int id;
  char name[32];
  int quantity;
  float price;
} Order;

// Functions
void printProducts(Product* products, int numProducts) {
  printf("Product List:\n");
  for (int i = 0; i < numProducts; i++) {
    printf("%d. %s (%d, $%.2f)\n", i + 1, products[i].name, products[i].quantity, products[i].price);
  }
}

void printOrders(Order* orders, int numOrders) {
  printf("Order List:\n");
  for (int i = 0; i < numOrders; i++) {
    printf("%d. %s (%d, $%.2f)\n", i + 1, orders[i].name, orders[i].quantity, orders[i].price);
  }
}

void addProduct(Product* products, int* numProducts, char* name, int quantity, float price) {
  Product newProduct = {0};
  strcpy(newProduct.name, name);
  newProduct.quantity = quantity;
  newProduct.price = price;
  products[*numProducts] = newProduct;
  (*numProducts)++;
}

void removeProduct(Product* products, int* numProducts, int index) {
  if (index < 0 || index >= *numProducts) {
    printf("Invalid index\n");
    return;
  }
  for (int i = index; i < *numProducts - 1; i++) {
    products[i] = products[i + 1];
  }
  (*numProducts)--;
}

void addOrder(Order* orders, int* numOrders, char* name, int quantity, float price) {
  Order newOrder = {0};
  strcpy(newOrder.name, name);
  newOrder.quantity = quantity;
  newOrder.price = price;
  orders[*numOrders] = newOrder;
  (*numOrders)++;
}

void removeOrder(Order* orders, int* numOrders, int index) {
  if (index < 0 || index >= *numOrders) {
    printf("Invalid index\n");
    return;
  }
  for (int i = index; i < *numOrders - 1; i++) {
    orders[i] = orders[i + 1];
  }
  (*numOrders)--;
}

// Main Function
int main() {
  Product products[100] = {0};
  int numProducts = 0;
  Order orders[100] = {0};
  int numOrders = 0;

  // Add products
  addProduct(products, &numProducts, "Apple", 5, 10.0);
  addProduct(products, &numProducts, "Banana", 10, 5.0);
  addProduct(products, &numProducts, "Orange", 8, 3.0);

  // Add orders
  addOrder(orders, &numOrders, "Apple", 2, 10.0);
  addOrder(orders, &numOrders, "Banana", 3, 5.0);
  addOrder(orders, &numOrders, "Orange", 1, 3.0);

  // Print products and orders
  printProducts(products, numProducts);
  printOrders(orders, numOrders);

  // Remove products and orders
  removeProduct(products, &numProducts, 0);
  removeOrder(orders, &numOrders, 0);

  // Print products and orders again
  printProducts(products, numProducts);
  printOrders(orders, numOrders);

  return 0;
}