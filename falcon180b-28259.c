//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100
#define MAX_QUANTITY 9999
#define MAX_PRICE 9999.99

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    int quantity;
    double price;
} Product;

void addProduct(Product* products, int numProducts, char* name, char* description, int quantity, double price) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            printf("Product already exists.\n");
            return;
        }
    }
    strcpy(products[numProducts].name, name);
    strcpy(products[numProducts].description, description);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;
    numProducts++;
}

void displayProducts(Product* products, int numProducts) {
    for (int i = 0; i < numProducts; i++) {
        printf("Name: %s\nDescription: %s\nQuantity: %d\nPrice: $%.2f\n\n", products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}

void updateProduct(Product* products, int numProducts, char* name, int quantity, double price) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            products[i].price = price;
            printf("Product updated.\n");
            return;
        }
    }
    printf("Product not found.\n");
}

void deleteProduct(Product* products, int* numProducts, char* name) {
    for (int i = 0; i < *numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            for (int j = i; j < *numProducts - 1; j++) {
                strcpy(products[j].name, products[j+1].name);
                strcpy(products[j].description, products[j+1].description);
                products[j].quantity = products[j+1].quantity;
                products[j].price = products[j+1].price;
            }
            (*numProducts)--;
            printf("Product deleted.\n");
            return;
        }
    }
    printf("Product not found.\n");
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Product 1", "Description 1", 10, 5.99);
    addProduct(products, numProducts, "Product 2", "Description 2", 20, 10.99);
    addProduct(products, numProducts, "Product 3", "Description 3", 30, 15.99);

    displayProducts(products, numProducts);

    updateProduct(products, numProducts, "Product 1", 5, 6.99);

    displayProducts(products, numProducts);

    deleteProduct(products, &numProducts, "Product 2");

    displayProducts(products, numProducts);

    return 0;
}