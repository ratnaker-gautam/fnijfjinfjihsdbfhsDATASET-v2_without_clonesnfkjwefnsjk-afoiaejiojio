//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products in the warehouse
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct product {
  char name[50];
  int quantity;
  float price;
} product;

// Define the structure of the warehouse
typedef struct warehouse {
  product products[MAX_PRODUCTS];
  int num_products;
} warehouse;

// Create a new warehouse
warehouse *create_warehouse() {
  warehouse *new_warehouse = malloc(sizeof(warehouse));
  if (new_warehouse == NULL) {
    fprintf(stderr, "Error: Could not allocate memory for warehouse.\n");
    exit(EXIT_FAILURE);
  }
  new_warehouse->num_products = 0;
  return new_warehouse;
}

// Add a product to the warehouse
int add_product(warehouse *warehouse, product *product) {
  if (warehouse->num_products >= MAX_PRODUCTS) {
    fprintf(stderr, "Error: Warehouse is full.\n");
    return -1;
  }
  warehouse->products[warehouse->num_products] = *product;
  warehouse->num_products++;
  return 0;
}

// Find a product in the warehouse by name
product *find_product_by_name(warehouse *warehouse, char *name) {
  for (int i = 0; i < warehouse->num_products; i++) {
    if (strcmp(warehouse->products[i].name, name) == 0) {
      return &warehouse->products[i];
    }
  }
  return NULL;
}

// Remove a product from the warehouse by name
int remove_product_by_name(warehouse *warehouse, char *name) {
  for (int i = 0; i < warehouse->num_products; i++) {
    if (strcmp(warehouse->products[i].name, name) == 0) {
      warehouse->products[i] = warehouse->products[warehouse->num_products - 1];
      warehouse->num_products--;
      return 0;
    }
  }
  return -1;
}

// Print the warehouse
void print_warehouse(warehouse *warehouse) {
  printf("Warehouse:\n");
  for (int i = 0; i < warehouse->num_products; i++) {
    printf("  - %s: %d units, $%.2f each\n",
           warehouse->products[i].name,
           warehouse->products[i].quantity,
           warehouse->products[i].price);
  }
}

// Free the memory allocated for the warehouse
void free_warehouse(warehouse *warehouse) {
  free(warehouse);
}

// Main function
int main() {
  // Create a new warehouse
  warehouse *warehouse = create_warehouse();

  // Add some products to the warehouse
  product product1 = {"Apple", 100, 0.50};
  add_product(warehouse, &product1);
  product product2 = {"Orange", 50, 0.75};
  add_product(warehouse, &product2);
  product product3 = {"Banana", 25, 1.00};
  add_product(warehouse, &product3);

  // Find a product in the warehouse by name
  product *product = find_product_by_name(warehouse, "Apple");
  if (product != NULL) {
    printf("Found product: %s, %d units, $%.2f each\n",
           product->name,
           product->quantity,
           product->price);
  } else {
    printf("Product not found.\n");
  }

  // Remove a product from the warehouse by name
  remove_product_by_name(warehouse, "Banana");

  // Print the warehouse
  print_warehouse(warehouse);

  // Free the memory allocated for the warehouse
  free_warehouse(warehouse);

  return 0;
}