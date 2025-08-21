//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

typedef struct product {
  char name[MAX_NAME_LENGTH];
  char description[MAX_DESCRIPTION_LENGTH];
  int quantity;
  float price;
} product;

product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(char *name, char *description, int quantity, float price) {
  if (num_products >= MAX_PRODUCTS) {
    printf("Error: cannot add more products, warehouse is full\n");
    return;
  }

  strcpy(products[num_products].name, name);
  strcpy(products[num_products].description, description);
  products[num_products].quantity = quantity;
  products[num_products].price = price;

  num_products++;
}

void remove_product(char *name) {
  int i;

  for (i = 0; i < num_products; i++) {
    if (strcmp(products[i].name, name) == 0) {
      products[i] = products[num_products - 1];
      num_products--;
      return;
    }
  }

  printf("Error: product not found\n");
}

void print_products() {
  int i;

  for (i = 0; i < num_products; i++) {
    printf("%s %s %d %f\n", products[i].name, products[i].description, products[i].quantity, products[i].price);
  }
}

int main() {
  // Add some products to the warehouse
  add_product("Apple", "A delicious fruit", 100, 1.0);
  add_product("Banana", "Another delicious fruit", 50, 0.5);
  add_product("Orange", "A citrus fruit", 25, 0.75);

  // Print the products in the warehouse
  print_products();

  // Remove a product from the warehouse
  remove_product("Banana");

  // Print the products in the warehouse again
  print_products();

  return 0;
}