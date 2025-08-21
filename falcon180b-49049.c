//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50

// Product structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} Product;

void addProduct(Product products[], int numProducts) {
    printf("Enter product name: ");
    scanf("%s", products[numProducts].name);
    printf("Enter product quantity: ");
    scanf("%d", &products[numProducts].quantity);
    printf("Enter product price: ");
    scanf("%f", &products[numProducts].price);
    numProducts++;
}

void displayProducts(Product products[], int numProducts) {
    printf("Product Name\tQuantity\tPrice\n");
    for (int i = 0; i < numProducts; i++) {
        printf("%s\t%d\t$%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

void searchProduct(Product products[], int numProducts) {
    printf("Enter product name to search: ");
    char searchName[MAX_NAME_LENGTH];
    scanf("%s", searchName);
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, searchName) == 0) {
            printf("Product found!\n");
            displayProductDetails(products[i]);
        }
    }
}

void displayProductDetails(Product product) {
    printf("Product Name: %s\n", product.name);
    printf("Quantity: %d\n", product.quantity);
    printf("Price: $%.2f\n", product.price);
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    // Add products
    addProduct(products, numProducts);
    addProduct(products, numProducts);
    addProduct(products, numProducts);

    // Display all products
    printf("All products:\n");
    displayProducts(products, numProducts);

    // Search for a product
    searchProduct(products, numProducts);

    return 0;
}