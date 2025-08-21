//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 20

struct Product {
    char name[MAX_NAME_LENGTH];
    int price;
    int quantity;
};

void print_products(struct Product products[], int num_products) {
    for (int i = 0; i < num_products; i++) {
        printf("%d. %s - $%d (%d in stock)\n", i + 1, products[i].name, products[i].price, products[i].quantity);
    }
}

void add_product(struct Product products[], int num_products, char *name, int price, int quantity) {
    strcpy(products[num_products].name, name);
    products[num_products].price = price;
    products[num_products].quantity = quantity;
    num_products++;
}

void remove_product(struct Product products[], int num_products, int index) {
    for (int i = index; i < num_products - 1; i++) {
        products[i] = products[i + 1];
    }
    num_products--;
}

void update_product(struct Product products[], int num_products, int index, char *name, int price, int quantity) {
    strcpy(products[index].name, name);
    products[index].price = price;
    products[index].quantity = quantity;
}

int main() {
    struct Product products[MAX_PRODUCTS];
    int num_products = 0;

    add_product(products, num_products, "Product 1", 10, 10);
    add_product(products, num_products, "Product 2", 20, 20);
    add_product(products, num_products, "Product 3", 30, 30);
    add_product(products, num_products, "Product 4", 40, 40);
    add_product(products, num_products, "Product 5", 50, 50);

    print_products(products, num_products);

    remove_product(products, num_products, 2);

    print_products(products, num_products);

    update_product(products, num_products, 3, "Product 6", 60, 60);

    print_products(products, num_products);

    return 0;
}