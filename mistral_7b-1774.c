//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Greetings, fellow geeks!
 * Let us embark on this grand adventure of creating an inventory system
 * for our fictional store, 'GeekMart'!
 *
 * The product inventory will be stored in an array, with each element
 * representing a single product.
 *
 * We'll begin by defining some constants and data structures.
 */

#define MAX_PRODUCTS 50
#define PRODUCT_NAME_LENGTH 50
#define PRODUCT_QUANTITY_LENGTH 10

typedef struct Product {
 char name[PRODUCT_NAME_LENGTH];
 int quantity;
} Product;

/*
 * Now, let's declare our global variables and initialize them.
 * We'll keep track of the number of products in our inventory.
 */

Product inventory[MAX_PRODUCTS];
int num_products = 0;

/*
 * Here comes our 'init_product' function, which initializes a new product
 * with given name and sets its initial quantity to zero.
 */

void init_product(Product* product, const char* name) {
 strcpy(product->name, name);
 product->quantity = 0;
}

/*
 * The 'add_product' function adds a new product to our inventory.
 * It checks if the inventory is full before adding the product.
 */

void add_product(const char* name) {
 if (num_products >= MAX_PRODUCTS) {
 printf("Error: Inventory is full.\n");
 return;
 }

 init_product(&inventory[num_products], name);
 num_products++;
 printf("Product '%s' added successfully.\n", name);
}

/*
 * The 'get_product' function returns a pointer to a product with the given name.
 * It returns NULL if the product is not found.
 */

Product* get_product(const char* name) {
 for (int i = 0; i < num_products; i++) {
 if (strcmp(inventory[i].name, name) == 0) {
 return &inventory[i];
 }
 }

 return NULL;
}

/*
 * The 'update_product_quantity' function updates the quantity of a product.
 * It returns -1 if the product is not found.
 */

int update_product_quantity(const char* name, int new_quantity) {
 Product* product = get_product(name);
 if (product == NULL) {
 return -1;
 }

 product->quantity = new_quantity;
 return 0;
}

/*
 * Finally, let's add some test cases to showcase our functions.
 */

int main() {
 add_product("Keyboard");
 add_product("Mouse");
 add_product("Monitor");

 Product* keyboard = get_product("Keyboard");
 if (keyboard != NULL) {
 update_product_quantity(keyboard->name, 5);
 }

 return 0;
}