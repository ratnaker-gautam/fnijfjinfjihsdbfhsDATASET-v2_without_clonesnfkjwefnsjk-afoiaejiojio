//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_QUANTITY 1000
#define MAX_PRICE 1000000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    int price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(Product* product) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }
    memcpy(&products[num_products], product, sizeof(Product));
    num_products++;
}

void remove_product(int index) {
    if (index < 0 || index >= num_products) {
        printf("Error: Invalid product index.\n");
        return;
    }
    memmove(&products[index], &products[index+1], sizeof(Product) * (num_products - index - 1));
    num_products--;
}

void print_products() {
    printf("Product Name\tProduct Description\tQuantity\tPrice\n");
    for (int i = 0; i < num_products; i++) {
        printf("%-50s\t%-100s\t%d\t%d\n", products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}

int main() {
    add_product(&(Product){.name="Apple",.description="Fresh and juicy",.quantity=100,.price=50});
    add_product(&(Product){.name="Banana",.description="Yellow and ripe",.quantity=200,.price=25});
    print_products();
    remove_product(0);
    print_products();
    return 0;
}