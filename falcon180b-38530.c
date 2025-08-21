//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_CATEGORY_LENGTH 50
#define MAX_BRAND_LENGTH 50
#define MAX_QUANTITY 1000

struct product {
    char name[MAX_NAME_LENGTH];
    char category[MAX_CATEGORY_LENGTH];
    char brand[MAX_BRAND_LENGTH];
    int quantity;
};

int main() {
    int num_products;
    struct product products[MAX_PRODUCTS];

    // Initialize products
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        products[i].quantity = 0;
    }

    // Get number of products from user
    printf("Enter the number of products: ");
    scanf("%d", &num_products);

    // Read product information from user
    for (int i = 0; i < num_products; i++) {
        printf("Product %d:\n", i + 1);
        printf("Name: ");
        scanf("%s", products[i].name);
        printf("Category: ");
        scanf("%s", products[i].category);
        printf("Brand: ");
        scanf("%s", products[i].brand);
        printf("Quantity: ");
        scanf("%d", &products[i].quantity);
    }

    // Display product information
    printf("\nProduct Inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("Product %d:\n", i + 1);
        printf("Name: %s\n", products[i].name);
        printf("Category: %s\n", products[i].category);
        printf("Brand: %s\n", products[i].brand);
        printf("Quantity: %d\n", products[i].quantity);
    }

    return 0;
}