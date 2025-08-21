//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct Product {
    char name[50];
    int quantity;
    float price;
};

void addProduct(struct Product* products, int size, char* name, int quantity, float price) {
    struct Product newProduct;
    strcpy(newProduct.name, name);
    newProduct.quantity = quantity;
    newProduct.price = price;
    products[size] = newProduct;
}

void removeProduct(struct Product* products, int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(products[i].name, name) == 0) {
            for (int j = i; j < size - 1; j++) {
                products[j] = products[j + 1];
            }
            size--;
            return;
        }
    }
}

void updateProduct(struct Product* products, int size, char* name, int quantity, float price) {
    for (int i = 0; i < size; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            products[i].price = price;
            return;
        }
    }
}

void displayProducts(struct Product* products, int size) {
    for (int i = 0; i < size; i++) {
        printf("Name: %s, Quantity: %d, Price: $%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

int main() {
    struct Product products[10];
    int size = 0;

    addProduct(products, size, "Apple", 100, 0.5);
    addProduct(products, size, "Banana", 200, 0.3);
    addProduct(products, size, "Orange", 150, 0.4);

    displayProducts(products, size);

    removeProduct(products, size, "Banana");
    updateProduct(products, size, "Apple", 120, 0.55);
    displayProducts(products, size);

    return 0;
}