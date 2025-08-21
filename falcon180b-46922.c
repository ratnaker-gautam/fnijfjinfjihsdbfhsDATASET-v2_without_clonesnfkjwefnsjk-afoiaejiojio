//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_SIZE 50
#define MAX_DESCRIPTION_SIZE 200

typedef struct {
    char name[MAX_NAME_SIZE];
    char description[MAX_DESCRIPTION_SIZE];
    int quantity;
    double price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(Product* product) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Too many products!\n");
        return;
    }
    memcpy(&products[num_products], product, sizeof(Product));
    num_products++;
}

void remove_product(int index) {
    if (index < 0 || index >= num_products) {
        printf("Error: Invalid product index!\n");
        return;
    }
    num_products--;
    memmove(&products[index], &products[index + 1], sizeof(Product) * (num_products - index));
}

void print_products() {
    printf("Product Inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d. %s (%s)\n", i + 1, products[i].name, products[i].description);
    }
}

void search_product(char* query) {
    int results = 0;
    for (int i = 0; i < num_products; i++) {
        if (strstr(products[i].name, query) || strstr(products[i].description, query)) {
            printf("%s\n", products[i].name);
            results++;
        }
    }
    if (results == 0) {
        printf("No products found!\n");
    }
}

int main() {
    Product p1 = {"Red Rose", "A beautiful red rose.", 10, 5.99};
    Product p2 = {"Chocolate Box", "A box of delicious chocolates.", 5, 19.99};
    Product p3 = {"Teddy Bear", "A cute and cuddly teddy bear.", 8, 9.99};

    add_product(&p1);
    add_product(&p2);
    add_product(&p3);

    print_products();

    search_product("rose");

    remove_product(1);

    print_products();

    return 0;
}