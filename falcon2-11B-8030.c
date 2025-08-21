//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char name[100];
    int quantity;
} Product;

typedef struct {
    int id;
    char name[100];
} Supplier;

int main() {
    // Create an array of suppliers
    Supplier suppliers[10];

    // Initialize suppliers
    for (int i = 0; i < 10; i++) {
        strcpy(suppliers[i].name, "Supplier " + i);
        suppliers[i].id = i;
    }

    // Create an array of products
    Product products[100];

    // Initialize products
    for (int i = 0; i < 100; i++) {
        sprintf(products[i].name, "Product %d", i);
        products[i].id = i;
        products[i].quantity = 0;
    }

    // Add a new supplier
    int newSupplierId = 5;
    strcpy(suppliers[newSupplierId].name, "New Supplier");
    suppliers[newSupplierId].id = newSupplierId;

    // Add a new product
    int newProductId = 50;
    strcpy(products[newProductId].name, "New Product");
    products[newProductId].id = newProductId;
    products[newProductId].quantity = 10;

    // Print suppliers
    printf("Suppliers:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d - %s\n", suppliers[i].id, suppliers[i].name);
    }

    // Print products
    printf("\nProducts:\n");
    for (int i = 0; i < 100; i++) {
        printf("%d - %s - %d\n", products[i].id, products[i].name, products[i].quantity);
    }

    // Update product quantity
    products[newProductId].quantity += 5;

    // Print updated products
    printf("\nUpdated Products:\n");
    for (int i = 0; i < 100; i++) {
        printf("%d - %s - %d\n", products[i].id, products[i].name, products[i].quantity);
    }

    // Delete a product
    products[newProductId].quantity = 0;
    products[newProductId].id = -1;

    // Print updated products
    printf("\nUpdated Products:\n");
    for (int i = 0; i < 100; i++) {
        printf("%d - %s - %d\n", products[i].id, products[i].name, products[i].quantity);
    }

    return 0;
}