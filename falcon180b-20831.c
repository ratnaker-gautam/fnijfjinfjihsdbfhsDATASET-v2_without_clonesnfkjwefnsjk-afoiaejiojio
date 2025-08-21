//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_QTY 1000

struct product {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
};

void add_product(struct product products[], int count, char* name, int qty, float price) {
    if (count >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strncpy(products[count].name, name, MAX_NAME_LEN);
    products[count].quantity = qty;
    products[count].price = price;

    printf("Product added successfully.\n");
    count++;
}

void update_product(struct product products[], int count, int index, char* name, int qty, float price) {
    if (index >= count) {
        printf("Error: Invalid product index.\n");
        return;
    }

    strncpy(products[index].name, name, MAX_NAME_LEN);
    products[index].quantity = qty;
    products[index].price = price;

    printf("Product updated successfully.\n");
}

void delete_product(struct product products[], int count, int index) {
    if (index >= count) {
        printf("Error: Invalid product index.\n");
        return;
    }

    for (int i = index; i < count - 1; i++) {
        products[i] = products[i + 1];
    }
    count--;

    printf("Product deleted successfully.\n");
}

void display_products(struct product products[], int count) {
    printf("Product ID | Name | Quantity | Price\n");
    for (int i = 0; i < count; i++) {
        printf("%d | %s | %d | %.2f\n", i + 1, products[i].name, products[i].quantity, products[i].price);
    }
}

int main() {
    struct product products[MAX_PRODUCTS];
    int count = 0;

    add_product(products, count, "Apple", 100, 0.50);
    add_product(products, count, "Orange", 200, 0.75);
    add_product(products, count, "Banana", 300, 0.25);

    display_products(products, count);

    update_product(products, count, 0, "Red Apple", 150, 0.60);

    display_products(products, count);

    delete_product(products, count, 2);

    display_products(products, count);

    return 0;
}