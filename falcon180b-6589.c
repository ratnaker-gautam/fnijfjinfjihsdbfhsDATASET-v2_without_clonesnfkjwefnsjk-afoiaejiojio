//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_PRODUCT_NAME_LENGTH 50

typedef struct product {
  char name[MAX_PRODUCT_NAME_LENGTH];
  int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(char* name) {
  strcpy(products[num_products].name, name);
  products[num_products].quantity = 0;
  num_products++;
}

void remove_product(char* name) {
  int i;
  for (i = 0; i < num_products; i++) {
    if (strcmp(products[i].name, name) == 0) {
      num_products--;
      memmove(&products[i], &products[i+1], (num_products-i)*sizeof(Product));
      break;
    }
  }
}

void update_quantity(char* name, int quantity) {
  int i;
  for (i = 0; i < num_products; i++) {
    if (strcmp(products[i].name, name) == 0) {
      products[i].quantity = quantity;
      break;
    }
  }
}

void display_products() {
  int i;
  printf("Product Inventory:\n");
  for (i = 0; i < num_products; i++) {
    printf("%s: %d\n", products[i].name, products[i].quantity);
  }
}

int main() {
  add_product("Apples");
  add_product("Oranges");
  display_products();
  update_quantity("Apples", 10);
  remove_product("Oranges");
  display_products();
  return 0;
}