//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100
#define MAX_PRICE 100000

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    float price;
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products;

void add_product(Product* p) {
    num_products++;
}

void remove_product(int index) {
    num_products--;
}

void print_products() {
    printf("Name\tDescription\tPrice\tQuantity\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s\t%s\t%.2f\t%d\n", products[i].name, products[i].description, products[i].price, products[i].quantity);
    }
}

int main() {
    num_products = 0;
    add_product(&products[num_products]);
    strcpy(products[num_products].name, "Product 1");
    strcpy(products[num_products].description, "This is product 1");
    products[num_products].price = 10.50;
    products[num_products].quantity = 50;
    num_products++;

    add_product(&products[num_products]);
    strcpy(products[num_products].name, "Product 2");
    strcpy(products[num_products].description, "This is product 2");
    products[num_products].price = 20.75;
    products[num_products].quantity = 75;
    num_products++;

    print_products();

    remove_product(1);
    print_products();

    return 0;
}