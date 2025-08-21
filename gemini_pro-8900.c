//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCT_NAME_LEN 255
#define MAX_PRODUCT_DESCRIPTION_LEN 1024
#define MAX_PRODUCT_PRICE 1000000

typedef struct product {
  char name[MAX_PRODUCT_NAME_LEN + 1];
  char description[MAX_PRODUCT_DESCRIPTION_LEN + 1];
  int price;
  int quantity;
} product_t;

void print_product(product_t product) {
  printf("Product: %s\n", product.name);
  printf("Description: %s\n", product.description);
  printf("Price: %d\n", product.price);
  printf("Quantity: %d\n", product.quantity);
  printf("\n");
}

int main() {
  // Create a product database
  product_t database[100];
  // Initialize the database
  for (int i = 0; i < 100; i++) {
    strcpy(database[i].name, "");
    strcpy(database[i].description, "");
    database[i].price = 0;
    database[i].quantity = 0;
  }
  // Add some products to the database
  strcpy(database[0].name, "Apple");
  strcpy(database[0].description, "A delicious fruit");
  database[0].price = 100;
  database[0].quantity = 100;
  strcpy(database[1].name, "Orange");
  strcpy(database[1].description, "A citrus fruit");
  database[1].price = 150;
  database[1].quantity = 50;
  // Print the product database
  for (int i = 0; i < 100; i++) {
    if (strlen(database[i].name) > 0) {
      print_product(database[i]);
    }
  }
  return 0;
}