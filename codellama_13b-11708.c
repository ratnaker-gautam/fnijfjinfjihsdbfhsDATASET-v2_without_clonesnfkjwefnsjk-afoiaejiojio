//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: enthusiastic
/*
 * C Product Inventory System
 *
 * This program is a unique example of a product inventory system written in C.
 * It is designed to be easy to use and understand, with a user-friendly interface.
 *
 * Features:
 *  - Add new products
 *  - Remove products
 *  - Update product information
 *  - Search for products
 *  - View inventory
 *
 * Usage:
 *  - To add a new product, type 'add' and follow the prompts.
 *  - To remove a product, type 'remove' and follow the prompts.
 *  - To update product information, type 'update' and follow the prompts.
 *  - To search for products, type 'search' and follow the prompts.
 *  - To view the inventory, type 'inventory' and follow the prompts.
 *
 * Note: This program is a simple example and is not intended to be used in a real-world environment.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

// Product structure
typedef struct {
  char name[50];
  int quantity;
  float price;
} Product;

// Inventory array
Product inventory[MAX_PRODUCTS];

// Function prototypes
void addProduct();
void removeProduct();
void updateProduct();
void searchProduct();
void viewInventory();

int main() {
  // Initialize the inventory array
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    inventory[i].name[0] = '\0';
    inventory[i].quantity = 0;
    inventory[i].price = 0.0;
  }

  // Main menu
  while (1) {
    printf("1. Add a product\n");
    printf("2. Remove a product\n");
    printf("3. Update product information\n");
    printf("4. Search for a product\n");
    printf("5. View inventory\n");
    printf("6. Exit\n");
    printf("Enter a choice: ");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        addProduct();
        break;
      case 2:
        removeProduct();
        break;
      case 3:
        updateProduct();
        break;
      case 4:
        searchProduct();
        break;
      case 5:
        viewInventory();
        break;
      case 6:
        exit(0);
      default:
        printf("Invalid choice\n");
    }
  }

  return 0;
}

// Add a product
void addProduct() {
  printf("Enter the product name: ");
  scanf("%s", inventory[MAX_PRODUCTS].name);
  printf("Enter the quantity: ");
  scanf("%d", &inventory[MAX_PRODUCTS].quantity);
  printf("Enter the price: ");
  scanf("%f", &inventory[MAX_PRODUCTS].price);
  printf("Product added successfully\n");
}

// Remove a product
void removeProduct() {
  printf("Enter the product name: ");
  scanf("%s", inventory[MAX_PRODUCTS].name);
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    if (strcmp(inventory[i].name, inventory[MAX_PRODUCTS].name) == 0) {
      inventory[i].name[0] = '\0';
      inventory[i].quantity = 0;
      inventory[i].price = 0.0;
      break;
    }
  }
  printf("Product removed successfully\n");
}

// Update product information
void updateProduct() {
  printf("Enter the product name: ");
  scanf("%s", inventory[MAX_PRODUCTS].name);
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    if (strcmp(inventory[i].name, inventory[MAX_PRODUCTS].name) == 0) {
      printf("Enter the new quantity: ");
      scanf("%d", &inventory[i].quantity);
      printf("Enter the new price: ");
      scanf("%f", &inventory[i].price);
      break;
    }
  }
  printf("Product information updated successfully\n");
}

// Search for a product
void searchProduct() {
  printf("Enter the product name: ");
  scanf("%s", inventory[MAX_PRODUCTS].name);
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    if (strcmp(inventory[i].name, inventory[MAX_PRODUCTS].name) == 0) {
      printf("Product found: %s\n", inventory[i].name);
      printf("Quantity: %d\n", inventory[i].quantity);
      printf("Price: %.2f\n", inventory[i].price);
      break;
    }
  }
  printf("Product not found\n");
}

// View inventory
void viewInventory() {
  printf("Inventory:\n");
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    if (inventory[i].name[0] != '\0') {
      printf("%s: %d\n", inventory[i].name, inventory[i].quantity);
      printf("Price: %.2f\n", inventory[i].price);
    }
  }
}