//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200
#define MAX_PRICE_LENGTH 10
#define MAX_QUANTITY_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    char price[MAX_PRICE_LENGTH];
    int quantity;
} Product;

int main() {
    Product products[MAX_PRODUCTS];
    int num_products = 0;

    // Initialize the products array with default values
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(products[i].name, "");
        strcpy(products[i].description, "");
        strcpy(products[i].price, "");
        products[i].quantity = 0;
    }

    // Read in the product data from a file
    FILE *fp = fopen("products.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open products file.\n");
        exit(1);
    }

    while (fscanf(fp, "%s %s %s %d\n", products[num_products].name, products[num_products].description, products[num_products].price, &(products[num_products].quantity))!= EOF) {
        num_products++;
    }

    fclose(fp);

    // Display the product inventory
    printf("Product Inventory:\n");
    printf("-------------------\n");
    printf("Name\tDescription\tPrice\tQuantity\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s\t%s\t%s\t%d\n", products[i].name, products[i].description, products[i].price, products[i].quantity);
    }

    return 0;
}