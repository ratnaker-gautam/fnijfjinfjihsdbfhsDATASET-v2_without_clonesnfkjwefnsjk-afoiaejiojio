//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    float price;
} Product;

int num_products = 0;
Product products[MAX_PRODUCTS];

void add_product(Product* product) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: product inventory is full\n");
        return;
    }

    strcpy(products[num_products].name, product->name);
    strcpy(products[num_products].description, product->description);
    products[num_products].quantity = product->quantity;
    products[num_products].price = product->price;

    num_products++;
}

void remove_product(int index) {
    if (index < 0 || index >= num_products) {
        printf("Error: product index out of range\n");
        return;
    }

    num_products--;
}

void display_products() {
    printf("Product Inventory:\n");
    printf("-----------------\n");
    printf("ID\tName\tDescription\tQuantity\tPrice\n");

    for (int i = 0; i < num_products; i++) {
        printf("%d\t%s\t%s\t%d\t$%.2f\n", i + 1, products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}

int main() {
    Product product1 = {"Product 1", "This is product 1", 10, 5.99};
    add_product(&product1);

    Product product2 = {"Product 2", "This is product 2", 20, 7.99};
    add_product(&product2);

    display_products();

    remove_product(1);

    display_products();

    return 0;
}