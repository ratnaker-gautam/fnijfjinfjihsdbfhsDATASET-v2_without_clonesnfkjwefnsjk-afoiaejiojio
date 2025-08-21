//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100
#define MAX_CATEGORY_LEN 20
#define MAX_QUANTITY 1000

// struct to store product information
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    char category[MAX_CATEGORY_LEN];
    int quantity;
} Product;

// function to compare two products based on their IDs
int compare_products(const void *a, const void *b) {
    const Product *product_a = (const Product *) a;
    const Product *product_b = (const Product *) b;
    return (product_a->id - product_b->id);
}

// function to print the product inventory
void print_inventory(Product *inventory, int num_products) {
    printf("Product Inventory:\n");
    printf("--------------------\n");
    printf("ID\tName\tDescription\tCategory\tQuantity\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d\t%s\t%s\t%s\t%d\n", inventory[i].id, inventory[i].name, inventory[i].description, inventory[i].category, inventory[i].quantity);
    }
    printf("\n");
}

// main function
int main() {
    Product inventory[MAX_PRODUCTS];
    int num_products = 0;

    // initialize the inventory with some products
    inventory[num_products].id = 1;
    strcpy(inventory[num_products].name, "Product 1");
    strcpy(inventory[num_products].description, "This is product 1");
    strcpy(inventory[num_products].category, "Category 1");
    inventory[num_products].quantity = 100;
    num_products++;

    inventory[num_products].id = 2;
    strcpy(inventory[num_products].name, "Product 2");
    strcpy(inventory[num_products].description, "This is product 2");
    strcpy(inventory[num_products].category, "Category 2");
    inventory[num_products].quantity = 200;
    num_products++;

    // sort the inventory by ID
    qsort(inventory, num_products, sizeof(Product), compare_products);

    // print the inventory
    print_inventory(inventory, num_products);

    return 0;
}