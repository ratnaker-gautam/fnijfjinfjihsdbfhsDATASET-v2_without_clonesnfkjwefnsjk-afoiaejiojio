//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000
#define MAX_PRICE 100000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(Product* p) {
    strncpy(products[num_products].name, p->name, MAX_NAME_LENGTH);
    products[num_products].quantity = p->quantity;
    products[num_products].price = p->price;
    num_products++;
}

void remove_product(int index) {
    if (index >= 0 && index < num_products) {
        num_products--;
        for (int i = index; i < num_products; i++) {
            strncpy(products[i].name, products[i+1].name, MAX_NAME_LENGTH);
            products[i].quantity = products[i+1].quantity;
            products[i].price = products[i+1].price;
        }
    }
}

void print_products() {
    for (int i = 0; i < num_products; i++) {
        printf("%s: %d in stock, $%.2f each\n", products[i].name, products[i].quantity, products[i].price);
    }
}

int main() {
    Product p1 = {"Widget", 50, 5.99};
    Product p2 = {"Gizmo", 25, 9.99};
    Product p3 = {"Doodad", 100, 1.99};

    add_product(&p1);
    add_product(&p2);
    add_product(&p3);

    print_products();

    remove_product(1);

    print_products();

    return 0;
}