//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a product
struct product {
  char name[50];
  int quantity;
  float price;
};

// Function to add a product to the inventory
void add_product(struct product *inventory, char *name, int quantity, float price) {
  strcpy(inventory->name, name);
  inventory->quantity = quantity;
  inventory->price = price;
}

// Function to remove a product from the inventory
void remove_product(struct product *inventory, char *name) {
  for (int i = 0; i < 50; i++) {
    if (strcmp(inventory[i].name, name) == 0) {
      inventory[i].quantity = 0;
      inventory[i].price = 0;
      break;
    }
  }
}

// Function to display the inventory
void display_inventory(struct product inventory[50]) {
  for (int i = 0; i < 50; i++) {
    printf("Product: %s\nQuantity: %d\nPrice: %.2f\n\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
  }
}

int main() {
  struct product inventory[50];

  // Add some products to the inventory
  add_product(&inventory[0], "Apple", 10, 1.50);
  add_product(&inventory[1], "Banana", 20, 0.75);
  add_product(&inventory[2], "Orange", 30, 0.50);

  // Remove a product from the inventory
  remove_product(&inventory[1], "Banana");

  // Display the inventory
  display_inventory(inventory);

  return 0;
}