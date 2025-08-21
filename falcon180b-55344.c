//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

struct product {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    double price;
};

int main() {
    int num_products = 0;
    struct product products[MAX_PRODUCTS];

    // Initialize the products array
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(products[i].name, "");
        strcpy(products[i].description, "");
        products[i].quantity = 0;
        products[i].price = 0.0;
    }

    // Read products from a file
    FILE *fp = fopen("products.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open products file.\n");
        exit(1);
    }

    while (fscanf(fp, "%s %s %d %lf\n", products[num_products].name, products[num_products].description, &products[num_products].quantity, &products[num_products].price)!= EOF) {
        num_products++;
        if (num_products >= MAX_PRODUCTS) {
            printf("Error: Too many products in file.\n");
            exit(1);
        }
    }

    fclose(fp);

    // Print the products
    printf("Product Inventory:\n");
    printf("-------------------\n");
    for (int i = 0; i < num_products; i++) {
        printf("%-50s %-200s %d $%.2f\n", products[i].name, products[i].description, products[i].quantity, products[i].price);
    }

    return 0;
}