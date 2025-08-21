//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_SIZE 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_SIZE];
    int quantity;
    float price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(Product* product) {
    strcpy(products[num_products].name, product->name);
    products[num_products].quantity = product->quantity;
    products[num_products].price = product->price;
    num_products++;
}

void remove_product(int index) {
    for (int i = index; i < num_products - 1; i++) {
        strcpy(products[i].name, products[i + 1].name);
        products[i].quantity = products[i + 1].quantity;
        products[i].price = products[i + 1].price;
    }
    num_products--;
}

void print_products() {
    printf("Product Inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("Name: %s\n", products[i].name);
        printf("Quantity: %d\n", products[i].quantity);
        printf("Price: $%.2f\n", products[i].price);
        printf("\n");
    }
}

int main() {
    Product new_product = {"Apple", 10, 0.50};
    add_product(&new_product);

    Product* search_product = &products[0];
    char search_name[MAX_NAME_SIZE];
    strcpy(search_name, "Apple");

    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, search_name) == 0) {
            search_product = &products[i];
            break;
        }
    }

    search_product->price = 0.75;

    print_products();

    remove_product(0);

    print_products();

    return 0;
}