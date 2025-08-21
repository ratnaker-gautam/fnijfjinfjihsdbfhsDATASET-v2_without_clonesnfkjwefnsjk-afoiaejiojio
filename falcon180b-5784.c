//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCT_NAME_LEN 100
#define MAX_PRODUCT_QTY 1000

typedef struct {
    char name[MAX_PRODUCT_NAME_LEN];
    int qty;
    double price;
} Product;

Product products[MAX_PRODUCT_QTY];
int num_products = 0;

int add_product(char* name, int qty, double price) {
    if (num_products >= MAX_PRODUCT_QTY) {
        printf("Error: Cannot add more products.\n");
        return -1;
    }

    strncpy(products[num_products].name, name, MAX_PRODUCT_NAME_LEN);
    products[num_products].qty = qty;
    products[num_products].price = price;

    num_products++;
    return 0;
}

int update_product(int index, char* name, int qty, double price) {
    if (index >= num_products || index < 0) {
        printf("Error: Invalid product index.\n");
        return -1;
    }

    strncpy(products[index].name, name, MAX_PRODUCT_NAME_LEN);
    products[index].qty = qty;
    products[index].price = price;

    return 0;
}

int remove_product(int index) {
    if (index >= num_products || index < 0) {
        printf("Error: Invalid product index.\n");
        return -1;
    }

    num_products--;
    for (int i = index; i < num_products; i++) {
        products[i] = products[i + 1];
    }

    return 0;
}

int display_products() {
    for (int i = 0; i < num_products; i++) {
        printf("%s - %d units - $%.2f\n", products[i].name, products[i].qty, products[i].price);
    }
}

int main() {
    add_product("Widget", 100, 10.99);
    add_product("Gizmo", 50, 19.99);

    display_products();

    update_product(0, "Widget", 75, 9.99);

    display_products();

    remove_product(1);

    display_products();

    return 0;
}