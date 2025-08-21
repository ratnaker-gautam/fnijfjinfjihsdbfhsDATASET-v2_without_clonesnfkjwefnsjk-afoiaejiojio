//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LEN 100
#define MAX_DESCRIPTION_LEN 500
#define MAX_CATEGORY_LEN 100
#define MAX_QUANTITY 10000
#define MAX_PRICE 1000000.0

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    char category[MAX_CATEGORY_LEN];
    int quantity;
    double price;
} Product;

int main() {
    int num_products = 0;
    Product products[MAX_PRODUCTS];

    // Initialize all products to default values
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(products[i].name, "");
        strcpy(products[i].description, "");
        strcpy(products[i].category, "");
        products[i].quantity = 0;
        products[i].price = 0.0;
    }

    // Read in products from file
    FILE* fp = fopen("products.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open products file.\n");
        exit(1);
    }

    while (fscanf(fp, "%s %s %s %d %lf\n", products[num_products].name, products[num_products].description, products[num_products].category, &products[num_products].quantity, &products[num_products].price) == 5) {
        num_products++;
        if (num_products >= MAX_PRODUCTS) {
            printf("Error: Too many products in file.\n");
            exit(1);
        }
    }

    fclose(fp);

    // Display all products
    printf("Product Inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s\t%s\t%s\t%d\t$%.2f\n", products[i].name, products[i].description, products[i].category, products[i].quantity, products[i].price);
    }

    return 0;
}