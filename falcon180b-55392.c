//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Product;

int main() {
    int num_products = 0;
    Product products[MAX_PRODUCTS];

    // Initialize the product array with default values
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(products[i].name, "Unknown");
        products[i].quantity = 0;
    }

    // Read in product information from a file
    FILE *fp = fopen("products.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open products.txt\n");
        exit(1);
    }

    char line[MAX_NAME_LENGTH];
    while (fgets(line, MAX_NAME_LENGTH, fp)!= NULL) {
        int pos = 0;
        while (line[pos]!= '\t') {
            products[num_products].name[pos] = line[pos];
            pos++;
        }
        products[num_products].name[pos] = '\0';
        pos += 2;
        while (line[pos]!= '\n') {
            products[num_products].quantity = products[num_products].quantity * 10 + line[pos] - '0';
            pos++;
        }
        num_products++;
    }
    fclose(fp);

    // Sort the product array by name
    for (int i = 0; i < num_products - 1; i++) {
        for (int j = i + 1; j < num_products; j++) {
            if (strcmp(products[i].name, products[j].name) > 0) {
                Product temp = products[i];
                products[i] = products[j];
                products[j] = temp;
            }
        }
    }

    // Display the sorted product information
    printf("Product Inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%-50s %d\n", products[i].name, products[i].quantity);
    }

    return 0;
}