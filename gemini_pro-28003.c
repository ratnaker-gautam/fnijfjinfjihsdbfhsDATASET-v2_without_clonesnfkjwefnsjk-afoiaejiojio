//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

typedef struct {
  int id;
  char name[50];
  int quantity;
  float price;
} product_t;

product_t products[MAX_PRODUCTS];
int num_products = 0;

void add_product(product_t product) {
  if (num_products >= MAX_PRODUCTS) {
    printf("Error: Maximum number of products reached.\n");
    return;
  }

  products[num_products] = product;
  num_products++;
}

void remove_product(int id) {
  for (int i = 0; i < num_products; i++) {
    if (products[i].id == id) {
      for (int j = i; j < num_products - 1; j++) {
        products[j] = products[j + 1];
      }
      num_products--;
      return;
    }
  }

  printf("Error: Product not found.\n");
}

void update_product(product_t product) {
  for (int i = 0; i < num_products; i++) {
    if (products[i].id == product.id) {
      products[i] = product;
      return;
    }
  }

  printf("Error: Product not found.\n");
}

void print_products() {
  printf("Products:\n");
  for (int i = 0; i < num_products; i++) {
    printf("  %d %s %d %.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
  }
}

int main() {
  // Add some products to the inventory
  product_t product1 = {1, "Apple", 100, 1.0};
  add_product(product1);

  product_t product2 = {2, "Orange", 50, 1.5};
  add_product(product2);

  product_t product3 = {3, "Banana", 25, 2.0};
  add_product(product3);

  // Print the inventory
  print_products();

  // Remove a product from the inventory
  remove_product(2);

  // Update a product in the inventory
  product_t product4 = {1, "Apple", 150, 1.2};
  update_product(product4);

  // Print the inventory again
  print_products();

  return 0;
}