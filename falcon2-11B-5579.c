//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

Product products[10];
int current_index = 0;

void add_product(char* name, int quantity, float price) {
    if (current_index >= 10) {
        printf("Product inventory is full. Cannot add more products.\n");
        return;
    }

    Product new_product = {.name = name,.quantity = quantity,.price = price};
    products[current_index++] = new_product;
}

void display_products() {
    for (int i = 0; i < current_index; i++) {
        Product product = products[i];
        printf("%s (%d) - $%.2f\n", product.name, product.quantity, product.price);
    }
}

void update_quantity(int index, int new_quantity) {
    if (index < 0 || index >= current_index) {
        printf("Invalid index.\n");
        return;
    }

    products[index].quantity = new_quantity;
}

void delete_product(int index) {
    if (index < 0 || index >= current_index) {
        printf("Invalid index.\n");
        return;
    }

    for (int i = index; i < current_index - 1; i++) {
        products[i] = products[i + 1];
    }

    current_index--;
}

int main() {
    add_product("Apple", 10, 0.50);
    add_product("Banana", 20, 0.25);
    add_product("Orange", 30, 0.35);

    display_products();

    update_quantity(1, 15);
    update_quantity(2, 25);
    update_quantity(0, 20);

    display_products();

    delete_product(2);

    display_products();

    return 0;
}