//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    int quantity;
    float price;
} Product;

void addProduct(Product* products, int numProducts, char* name, char* description, int quantity, float price) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            printf("Error: Product already exists.\n");
            return;
        }
    }
    strcpy(products[numProducts].name, name);
    strcpy(products[numProducts].description, description);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;
    printf("Product added successfully.\n");
}

void updateProduct(Product* products, int numProducts, char* name, char* description, int quantity, float price) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            strcpy(products[i].description, description);
            products[i].quantity = quantity;
            products[i].price = price;
            printf("Product updated successfully.\n");
            return;
        }
    }
    printf("Error: Product not found.\n");
}

void deleteProduct(Product* products, int* numProducts, char* name) {
    for (int i = 0; i < *numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            for (int j = i; j < *numProducts - 1; j++) {
                products[j] = products[j + 1];
            }
            (*numProducts)--;
            printf("Product deleted successfully.\n");
            return;
        }
    }
    printf("Error: Product not found.\n");
}

void displayProducts(Product* products, int numProducts) {
    printf("Product List:\n");
    printf("--------------------\n");
    for (int i = 0; i < numProducts; i++) {
        printf("%d. %s\n", i + 1, products[i].name);
        printf("Description: %s\n", products[i].description);
        printf("Quantity: %d\n", products[i].quantity);
        printf("Price: $%.2f\n\n", products[i].price);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apple", "Red and juicy", 100, 0.50);
    addProduct(products, numProducts, "Orange", "Citrusy and sweet", 50, 0.75);
    addProduct(products, numProducts, "Banana", "Yellow and curved", 200, 0.25);

    displayProducts(products, numProducts);

    updateProduct(products, numProducts, "Apple", "Red and juicy", 150, 0.60);

    displayProducts(products, numProducts);

    deleteProduct(products, &numProducts, "Banana");

    displayProducts(products, numProducts);

    return 0;
}