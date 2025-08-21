//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

typedef struct {
  int id;
  char name[50];
  int quantity;
  float price;
} product;

product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(product p) {
  if (num_products < MAX_PRODUCTS) {
    products[num_products++] = p;
  } else {
    printf("Error: Product inventory full.\n");
  }
}

void remove_product(int id) {
  int i;
  for (i = 0; i < num_products; i++) {
    if (products[i].id == id) {
      products[i] = products[num_products - 1];
      num_products--;
      break;
    }
  }
}

void update_product(int id, product p) {
  int i;
  for (i = 0; i < num_products; i++) {
    if (products[i].id == id) {
      products[i] = p;
      break;
    }
  }
}

void print_products() {
  int i;
  for (i = 0; i < num_products; i++) {
    printf("%d %s %d %.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
  }
}

int main() {
  product p1 = {1, "Apple", 10, 1.0};
  product p2 = {2, "Banana", 20, 1.5};
  product p3 = {3, "Orange", 30, 2.0};

  add_product(p1);
  add_product(p2);
  add_product(p3);

  print_products();

  remove_product(2);

  print_products();

  product p4 = {3, "Grapes", 40, 2.5};

  update_product(3, p4);

  print_products();

  return 0;
}