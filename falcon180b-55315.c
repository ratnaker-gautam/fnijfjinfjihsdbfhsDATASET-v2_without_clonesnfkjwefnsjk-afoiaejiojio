//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

// Define structure for a product
struct Product {
    char name[50];
    int quantity;
    float price;
};

// Function to compare two strings (for sorting)
int compareStrings(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

// Function to calculate total value of products in the warehouse
float calculateTotalValue(struct Product products[], int numProducts) {
    float totalValue = 0.0;

    for(int i=0; i<numProducts; i++) {
        totalValue += products[i].quantity * products[i].price;
    }

    return totalValue;
}

int main() {
    int numProducts;
    struct Product products[MAX_SIZE];

    // Initialize number of products
    numProducts = 0;

    // Add some sample products
    addProduct(&products[numProducts], "Apple", 100, 1.0);
    addProduct(&products[numProducts], "Banana", 50, 0.5);
    addProduct(&products[numProducts], "Cherry", 25, 2.0);
    numProducts += 3;

    // Sort products by name
    qsort(products, numProducts, sizeof(struct Product), compareStrings);

    // Print list of products
    printf("List of products:\n");
    for(int i=0; i<numProducts; i++) {
        printf("%s - %d units - $%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }

    // Calculate total value of products in the warehouse
    float totalValue = calculateTotalValue(products, numProducts);
    printf("\nTotal value of products in the warehouse: $%.2f\n", totalValue);

    return 0;
}

// Function to add a product to the warehouse
void addProduct(struct Product *product, char *name, int quantity, float price) {
    strcpy(product->name, name);
    product->quantity = quantity;
    product->price = price;
}