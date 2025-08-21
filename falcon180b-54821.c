//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CATEGORIES 50

typedef struct {
    char name[50];
    int id;
    float price;
} product;

typedef struct {
    char name[50];
    int id;
} category;

category categories[MAX_CATEGORIES];
product products[MAX_PRODUCTS];

int num_categories = 0;
int num_products = 0;

void add_category(char name[], int id) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].id = id;
    num_categories++;
}

void add_product(char name[], int id, float price) {
    strcpy(products[num_products].name, name);
    products[num_products].id = id;
    products[num_products].price = price;
    num_products++;
}

void print_categories() {
    printf("Categories:\n");
    for(int i=0; i<num_categories; i++) {
        printf("%d. %s\n", categories[i].id, categories[i].name);
    }
}

void print_products() {
    printf("Products:\n");
    for(int i=0; i<num_products; i++) {
        printf("%d. %s - $%.2f\n", products[i].id, products[i].name, products[i].price);
    }
}

int main() {
    add_category("Electronics", 1);
    add_category("Clothing", 2);
    add_category("Books", 3);

    add_product("iPhone", 1, 999.99);
    add_product("Samsung Galaxy", 1, 799.99);
    add_product("Macbook Pro", 1, 1499.99);
    add_product("T-Shirt", 2, 19.99);
    add_product("Jeans", 2, 49.99);
    add_product("Harry Potter", 3, 9.99);
    add_product("The Hunger Games", 3, 14.99);

    print_categories();
    print_products();

    return 0;
}