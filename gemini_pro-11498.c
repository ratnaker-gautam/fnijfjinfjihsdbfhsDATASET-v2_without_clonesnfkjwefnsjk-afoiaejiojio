//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
  int id;
  char name[50];
  int quantity;
  float price;
};

// Array of products
struct Product products[100];

// Number of products in the inventory
int num_products = 0;

// Function to add a new product to the inventory
void add_product(struct Product product) {
  // Check if the inventory is full
  if (num_products >= 100) {
    printf("Inventory is full. Cannot add new product.\n");
    return;
  }

  // Add the new product to the inventory
  products[num_products] = product;
  num_products++;
}

// Function to delete a product from the inventory
void delete_product(int id) {
  // Find the index of the product to be deleted
  int index = -1;
  for (int i = 0; i < num_products; i++) {
    if (products[i].id == id) {
      index = i;
      break;
    }
  }

  // Check if the product was found
  if (index == -1) {
    printf("Product not found in inventory.\n");
    return;
  }

  // Shift the products after the deleted product to the left
  for (int i = index + 1; i < num_products; i++) {
    products[i - 1] = products[i];
  }

  // Decrement the number of products in the inventory
  num_products--;
}

// Function to update the quantity of a product in the inventory
void update_quantity(int id, int quantity) {
  // Find the index of the product to be updated
  int index = -1;
  for (int i = 0; i < num_products; i++) {
    if (products[i].id == id) {
      index = i;
      break;
    }
  }

  // Check if the product was found
  if (index == -1) {
    printf("Product not found in inventory.\n");
    return;
  }

  // Update the quantity of the product
  products[index].quantity = quantity;
}

// Function to print the inventory
void print_inventory() {
  printf("Inventory:\n");
  for (int i = 0; i < num_products; i++) {
    printf("ID: %d, Name: %s, Quantity: %d, Price: %.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
  }
}

int main() {
  // Add some products to the inventory
  struct Product product1 = {1, "Apple", 10, 1.0};
  add_product(product1);

  struct Product product2 = {2, "Orange", 5, 1.5};
  add_product(product2);

  struct Product product3 = {3, "Banana", 15, 2.0};
  add_product(product3);

  // Print the inventory
  print_inventory();

  // Delete a product from the inventory
  delete_product(2);

  // Print the inventory
  print_inventory();

  // Update the quantity of a product in the inventory
  update_quantity(1, 20);

  // Print the inventory
  print_inventory();

  return 0;
}