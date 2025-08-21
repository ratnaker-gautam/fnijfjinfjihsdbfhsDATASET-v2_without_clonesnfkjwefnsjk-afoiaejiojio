//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200
#define MAX_QUANTITY 1000
#define MAX_PRICE 1000.00

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    float price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void addProduct() {
    num_products++;
    products[num_products-1].quantity = 0;
    products[num_products-1].price = 0.00;
}

void removeProduct(int index) {
    num_products--;
    for(int i=index; i<num_products; i++) {
        products[i] = products[i+1];
    }
}

void displayProducts() {
    printf("Product Name\tProduct Description\tQuantity\tPrice\n");
    for(int i=0; i<num_products; i++) {
        printf("%s\t%s\t%d\t$%.2f\n", products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}

void searchProduct(char* name) {
    int index = -1;
    for(int i=0; i<num_products; i++) {
        if(strcmp(products[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if(index!= -1) {
        printf("Product found:\n");
        printf("Name: %s\n", products[index].name);
        printf("Description: %s\n", products[index].description);
        printf("Quantity: %d\n", products[index].quantity);
        printf("Price: $%.2f\n", products[index].price);
    } else {
        printf("Product not found.\n");
    }
}

void updateProductQuantity(char* name, int quantity) {
    int index = -1;
    for(int i=0; i<num_products; i++) {
        if(strcmp(products[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if(index!= -1) {
        products[index].quantity += quantity;
        printf("Quantity of %s updated to %d.\n", name, products[index].quantity);
    } else {
        printf("Product not found.\n");
    }
}

void updateProductPrice(char* name, float price) {
    int index = -1;
    for(int i=0; i<num_products; i++) {
        if(strcmp(products[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if(index!= -1) {
        products[index].price = price;
        printf("Price of %s updated to $%.2f.\n", name, products[index].price);
    } else {
        printf("Product not found.\n");
    }
}

int main() {
    addProduct();
    addProduct();
    displayProducts();
    searchProduct("Product 1");
    updateProductQuantity("Product 1", 10);
    updateProductPrice("Product 1", 5.99);
    displayProducts();
    removeProduct(0);
    displayProducts();
    return 0;
}