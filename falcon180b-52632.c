//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define MAX_PRODUCTS 1000

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

Product products[MAX_PRODUCTS];

// Function to add a new product to the inventory
void addProduct(Product* product) {
    int index = 0;

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (products[i].name[0] == '\0') {
            index = i;
            break;
        }
    }

    strcpy(products[index].name, product->name);
    products[index].quantity = product->quantity;
    products[index].price = product->price;
}

// Function to update the quantity of a product in the inventory
void updateProductQuantity(char* name, int quantity) {
    int index = -1;

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    if (index!= -1) {
        products[index].quantity = quantity;
    } else {
        printf("Product not found.\n");
    }
}

// Function to display the inventory
void displayInventory() {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (products[i].name[0]!= '\0') {
            printf("Name: %s\nQuantity: %d\nPrice: %.2f\n", products[i].name, products[i].quantity, products[i].price);
        }
    }
}

int main() {
    Product newProduct = {"New Product", 10, 50.00};
    addProduct(&newProduct);

    updateProductQuantity("New Product", 5);

    displayInventory();

    return 0;
}