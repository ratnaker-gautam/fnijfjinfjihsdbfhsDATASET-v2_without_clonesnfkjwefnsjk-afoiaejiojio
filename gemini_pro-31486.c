//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the product structure
typedef struct product {
  char name[50];
  int quantity;
  float price;
} product;

// Define the inventory structure
typedef struct inventory {
  product products[100];
  int num_products;
} inventory;

// Create a new product
product create_product(char *name, int quantity, float price) {
  product new_product;
  strcpy(new_product.name, name);
  new_product.quantity = quantity;
  new_product.price = price;
  return new_product;
}

// Add a product to the inventory
void add_product(inventory *inv, product product) {
  inv->products[inv->num_products] = product;
  inv->num_products++;
}

// Print the inventory
void print_inventory(inventory *inv) {
  for (int i = 0; i < inv->num_products; i++) {
    printf("Product: %s\n", inv->products[i].name);
    printf("Quantity: %d\n", inv->products[i].quantity);
    printf("Price: %.2f\n\n", inv->products[i].price);
  }
}

// Find a product by name
product *find_product(inventory *inv, char *name) {
  for (int i = 0; i < inv->num_products; i++) {
    if (strcmp(inv->products[i].name, name) == 0) {
      return &inv->products[i];
    }
  }
  return NULL;
}

// Update a product's quantity
void update_quantity(inventory *inv, char *name, int quantity) {
  product *product = find_product(inv, name);
  if (product != NULL) {
    product->quantity = quantity;
  }
}

// Delete a product from the inventory
void delete_product(inventory *inv, char *name) {
  int index = -1;
  for (int i = 0; i < inv->num_products; i++) {
    if (strcmp(inv->products[i].name, name) == 0) {
      index = i;
      break;
    }
  }
  if (index != -1) {
    for (int i = index; i < inv->num_products - 1; i++) {
      inv->products[i] = inv->products[i + 1];
    }
    inv->num_products--;
  }
}

// Get the total value of the inventory
float get_total_value(inventory *inv) {
  float total = 0;
  for (int i = 0; i < inv->num_products; i++) {
    total += inv->products[i].quantity * inv->products[i].price;
  }
  return total;
}

// Main function
int main() {
  // Create a new inventory
  inventory inv;
  inv.num_products = 0;

  // Add some products to the inventory
  add_product(&inv, create_product("Apple", 10, 0.5));
  add_product(&inv, create_product("Banana", 20, 0.75));
  add_product(&inv, create_product("Orange", 30, 1.0));

  // Print the inventory
  printf("Inventory:\n");
  print_inventory(&inv);

  // Find a product by name
  product *product = find_product(&inv, "Apple");
  if (product != NULL) {
    printf("Product found: %s\n", product->name);
  }

  // Update a product's quantity
  update_quantity(&inv, "Orange", 40);

  // Delete a product from the inventory
  delete_product(&inv, "Banana");

  // Print the updated inventory
  printf("Updated inventory:\n");
  print_inventory(&inv);

  // Get the total value of the inventory
  float total_value = get_total_value(&inv);
  printf("Total value of the inventory: %.2f\n", total_value);

  return 0;
}