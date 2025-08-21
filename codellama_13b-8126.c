//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the struct for the product
typedef struct {
  int id;
  char name[50];
  float price;
  int quantity;
} Product;

// Define the struct for the inventory
typedef struct {
  int id;
  char name[50];
  Product products[100];
  int num_products;
} Inventory;

// Define the functions
void add_product(Inventory *inventory, Product product);
void remove_product(Inventory *inventory, int product_id);
void update_quantity(Inventory *inventory, int product_id, int quantity);
void print_inventory(Inventory *inventory);

// Implement the functions
void add_product(Inventory *inventory, Product product) {
  inventory->num_products++;
  inventory->products[inventory->num_products - 1] = product;
}

void remove_product(Inventory *inventory, int product_id) {
  for (int i = 0; i < inventory->num_products; i++) {
    if (inventory->products[i].id == product_id) {
      inventory->products[i] = inventory->products[inventory->num_products - 1];
      inventory->num_products--;
      break;
    }
  }
}

void update_quantity(Inventory *inventory, int product_id, int quantity) {
  for (int i = 0; i < inventory->num_products; i++) {
    if (inventory->products[i].id == product_id) {
      inventory->products[i].quantity = quantity;
      break;
    }
  }
}

void print_inventory(Inventory *inventory) {
  printf("Inventory:\n");
  for (int i = 0; i < inventory->num_products; i++) {
    printf("Product %d: %s, quantity: %d\n", inventory->products[i].id, inventory->products[i].name, inventory->products[i].quantity);
  }
}

// Main function
int main() {
  // Initialize the inventory
  Inventory inventory;
  strcpy(inventory.name, "ACME Inc.");
  inventory.num_products = 0;

  // Add some products to the inventory
  Product product1;
  product1.id = 1;
  strcpy(product1.name, "Widget A");
  product1.price = 10.99;
  product1.quantity = 100;
  add_product(&inventory, product1);

  Product product2;
  product2.id = 2;
  strcpy(product2.name, "Widget B");
  product2.price = 12.99;
  product2.quantity = 50;
  add_product(&inventory, product2);

  Product product3;
  product3.id = 3;
  strcpy(product3.name, "Widget C");
  product3.price = 15.99;
  product3.quantity = 25;
  add_product(&inventory, product3);

  // Update the quantity of a product
  update_quantity(&inventory, 2, 75);

  // Remove a product from the inventory
  remove_product(&inventory, 1);

  // Print the inventory
  print_inventory(&inventory);

  return 0;
}