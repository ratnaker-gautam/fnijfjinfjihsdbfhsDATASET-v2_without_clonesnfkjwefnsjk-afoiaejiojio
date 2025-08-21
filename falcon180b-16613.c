//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_CATEGORY_LENGTH 50
#define MAX_QUANTITY 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char category[MAX_CATEGORY_LENGTH];
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products;

void add_product(char *name, char *category, int quantity) {
    Product *product = &products[num_products];
    strcpy(product->name, name);
    strcpy(product->category, category);
    product->quantity = quantity;
    num_products++;
}

void print_products() {
    for (int i = 0; i < num_products; i++) {
        Product product = products[i];
        printf("%d. %s (%s) - %d units\n", i + 1, product.name, product.category, product.quantity);
    }
}

void search_product(char *name) {
    for (int i = 0; i < num_products; i++) {
        Product product = products[i];
        if (strcmp(product.name, name) == 0) {
            printf("Product found:\n");
            printf("Name: %s\n", product.name);
            printf("Category: %s\n", product.category);
            printf("Quantity: %d\n", product.quantity);
        }
    }
}

void update_quantity(char *name, int quantity) {
    for (int i = 0; i < num_products; i++) {
        Product product = products[i];
        if (strcmp(product.name, name) == 0) {
            product.quantity = quantity;
            printf("Quantity updated for %s\n", name);
            break;
        }
    }
}

int main() {
    add_product("Apple", "Fruits", 50);
    add_product("Banana", "Fruits", 25);
    add_product("Orange", "Fruits", 75);
    add_product("Laptop", "Electronics", 10);
    add_product("TV", "Electronics", 20);

    print_products();

    search_product("Laptop");

    update_quantity("Banana", 30);

    print_products();

    return 0;
}