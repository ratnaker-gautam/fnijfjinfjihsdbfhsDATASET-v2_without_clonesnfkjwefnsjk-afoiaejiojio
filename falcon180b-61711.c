//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUCTS 100

typedef struct {
    char name[100];
    char description[200];
    double price;
    int quantity;
} product;

void addProduct(product* products, int numProducts, char* name, char* description, double price, int quantity) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            printf("Product already exists.\n");
            return;
        }
    }
    strcpy(products[numProducts].name, name);
    strcpy(products[numProducts].description, description);
    products[numProducts].price = price;
    products[numProducts].quantity = quantity;
    numProducts++;
}

void displayProducts(product* products, int numProducts) {
    printf("Product List:\n");
    for (int i = 0; i < numProducts; i++) {
        printf("%d. %s - $%.2f - %d\n", i+1, products[i].name, products[i].price, products[i].quantity);
    }
}

void searchProduct(product* products, int numProducts, char* name) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            printf("Product found:\n");
            printf("%s - $%.2f - %d\n", products[i].name, products[i].price, products[i].quantity);
        }
    }
}

void updateProduct(product* products, int numProducts, char* name, double price, int quantity) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].price = price;
            products[i].quantity = quantity;
            printf("Product updated.\n");
            return;
        }
    }
    printf("Product not found.\n");
}

void deleteProduct(product* products, int* numProducts, char* name) {
    for (int i = 0; i < *numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            for (int j = i; j < *numProducts - 1; j++) {
                strcpy(products[j].name, products[j+1].name);
                strcpy(products[j].description, products[j+1].description);
                products[j].price = products[j+1].price;
                products[j].quantity = products[j+1].quantity;
            }
            (*numProducts)--;
            printf("Product deleted.\n");
            return;
        }
    }
    printf("Product not found.\n");
}

int main() {
    product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apple", "Red and juicy", 1.50, 100);
    addProduct(products, numProducts, "Banana", "Yellow and sweet", 1.00, 50);
    addProduct(products, numProducts, "Orange", "Orange and tangy", 2.00, 25);

    displayProducts(products, numProducts);

    searchProduct(products, numProducts, "Apple");

    updateProduct(products, numProducts, "Banana", 1.50, 75);

    deleteProduct(products, &numProducts, "Orange");

    displayProducts(products, numProducts);

    return 0;
}