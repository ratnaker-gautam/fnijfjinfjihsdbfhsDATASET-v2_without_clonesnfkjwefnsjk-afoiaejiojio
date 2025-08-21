//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 10000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products;

void init() {
    num_products = 0;
}

void add_product(Product product) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }
    products[num_products++] = product;
}

void print_products() {
    printf("Product Name | Quantity\n");
    for (int i = 0; i < num_products; i++) {
        printf("%-50s | %d\n", products[i].name, products[i].quantity);
    }
}

void search_product(char *name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            printf("Product found: %s | %d\n", name, products[i].quantity);
            return;
        }
    }
    printf("Product not found.\n");
}

void update_quantity(char *name, int quantity) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            printf("Quantity updated for product %s.\n", name);
            return;
        }
    }
    printf("Product not found.\n");
}

void delete_product(char *name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            for (int j = i; j < num_products - 1; j++) {
                products[j] = products[j + 1];
            }
            num_products--;
            printf("Product %s deleted.\n", name);
            return;
        }
    }
    printf("Product not found.\n");
}

int main() {
    init();
    add_product((Product) {"Apple", 10});
    add_product((Product) {"Banana", 20});
    add_product((Product) {"Orange", 30});
    print_products();
    search_product("Apple");
    update_quantity("Apple", 5);
    delete_product("Orange");
    print_products();
    return 0;
}