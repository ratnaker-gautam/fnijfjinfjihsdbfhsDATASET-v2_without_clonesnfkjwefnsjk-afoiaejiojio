//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    char name[20];
    int quantity;
} Product;

bool add_product(Product* product, char* name, int quantity) {
    if (quantity > 0 && (strlen(name) < 20)) {
        strcpy(product->name, name);
        product->quantity = quantity;
        return true;
    } else {
        return false;
    }
}

bool remove_product(Product* product, char* name, int quantity) {
    if (quantity > 0 && (strlen(name) < 20)) {
        if (product->quantity >= quantity) {
            product->quantity -= quantity;
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool update_product(Product* product, char* name, int quantity) {
    if (quantity > 0 && (strlen(name) < 20)) {
        if (product->quantity > quantity) {
            product->quantity -= quantity;
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

int main() {
    Product product1;
    strcpy(product1.name, "Product1");
    product1.quantity = 10;

    Product product2;
    strcpy(product2.name, "Product2");
    product2.quantity = 20;

    printf("Product1: %s, Quantity: %d\n", product1.name, product1.quantity);
    printf("Product2: %s, Quantity: %d\n", product2.name, product2.quantity);

    add_product(&product1, "Product1", 5);
    add_product(&product2, "Product2", 5);

    printf("After adding products:\n");
    printf("Product1: %s, Quantity: %d\n", product1.name, product1.quantity);
    printf("Product2: %s, Quantity: %d\n", product2.name, product2.quantity);

    remove_product(&product1, "Product1", 5);
    remove_product(&product2, "Product2", 5);

    printf("After removing products:\n");
    printf("Product1: %s, Quantity: %d\n", product1.name, product1.quantity);
    printf("Product2: %s, Quantity: %d\n", product2.name, product2.quantity);

    update_product(&product1, "Product1", 10);
    update_product(&product2, "Product2", 10);

    printf("After updating products:\n");
    printf("Product1: %s, Quantity: %d\n", product1.name, product1.quantity);
    printf("Product2: %s, Quantity: %d\n", product2.name, product2.quantity);

    return 0;
}