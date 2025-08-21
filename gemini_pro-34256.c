//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 200

typedef struct product {
  int id;
  char name[MAX_NAME_LEN];
  char description[MAX_DESCRIPTION_LEN];
  int quantity;
  float price;
} product;

product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(product new_product) {
  if (num_products >= MAX_PRODUCTS) {
    printf("Error: Warehouse is full!\n");
    return;
  }

  products[num_products++] = new_product;
}

void remove_product(int id) {
  int i;

  for (i = 0; i < num_products; i++) {
    if (products[i].id == id) {
      break;
    }
  }

  if (i == num_products) {
    printf("Error: Product not found!\n");
    return;
  }

  products[i] = products[num_products - 1];
  num_products--;
}

void update_product(product updated_product) {
  int i;

  for (i = 0; i < num_products; i++) {
    if (products[i].id == updated_product.id) {
      break;
    }
  }

  if (i == num_products) {
    printf("Error: Product not found!\n");
    return;
  }

  products[i] = updated_product;
}

void print_product(product product) {
  printf("ID: %d\n", product.id);
  printf("Name: %s\n", product.name);
  printf("Description: %s\n", product.description);
  printf("Quantity: %d\n", product.quantity);
  printf("Price: %.2f\n", product.price);
}

void print_all_products() {
  int i;

  for (i = 0; i < num_products; i++) {
    print_product(products[i]);
    printf("\n");
  }
}

void search_product(char *name) {
  int i;

  for (i = 0; i < num_products; i++) {
    if (strcmp(products[i].name, name) == 0) {
      print_product(products[i]);
      printf("\n");
    }
  }
}

int main() {
  product new_product = {1, "Apple", "A delicious red fruit", 100, 1.00};
  add_product(new_product);

  new_product = (product){2, "Banana", "A yellow fruit rich in potassium", 50, 0.50};
  add_product(new_product);

  new_product = (product){3, "Orange", "A citrus fruit with a sweet and tangy taste", 75, 0.75};
  add_product(new_product);

  print_all_products();

  remove_product(2);

  print_all_products();

  product updated_product = {1, "Apple", "A delicious red fruit, now with added vitamins!", 120, 1.20};
  update_product(updated_product);

  print_all_products();

  search_product("Orange");

  return 0;
}