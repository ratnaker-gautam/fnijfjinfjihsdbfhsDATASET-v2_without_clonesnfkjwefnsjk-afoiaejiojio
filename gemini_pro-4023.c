//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct product_t {
  char *name;
  int quantity;
} product_t;

int main() {
  // Define a pointer to an array of products.
  product_t *products = NULL;

  // Allocate memory for the array of products.
  products = calloc(100, sizeof(product_t));
  if (products == NULL) {
    fprintf(stderr, "Error: Could not allocate memory for products.\n");
    return EXIT_FAILURE;
  }

  // Initialize the array of products.
  for (int i = 0; i < 100; i++) {
    products[i].name = NULL;
    products[i].quantity = 0;
  }

  // Add a product to the array of products.
  products[0].name = strdup("Apples");
  products[0].quantity = 10;

  // Add another product to the array of products.
  products[1].name = strdup("Bananas");
  products[1].quantity = 15;

  // Print the array of products.
  for (int i = 0; i < 100; i++) {
    if (products[i].name != NULL) {
      printf("%s: %d\n", products[i].name, products[i].quantity);
    }
  }

  // Free the memory allocated for the array of products.
  for (int i = 0; i < 100; i++) {
    if (products[i].name != NULL) {
      free(products[i].name);
    }
  }
  free(products);

  return EXIT_SUCCESS;
}