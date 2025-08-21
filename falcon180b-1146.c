//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_CATEGORIES 10
#define MAX_CATEGORY_NAME_LENGTH 50

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
    int price;
    int category_id;
} Product;

typedef struct {
    char name[MAX_CATEGORY_NAME_LENGTH];
    int id;
} Category;

Category categories[MAX_CATEGORIES];
Product products[MAX_PRODUCTS];

int num_categories = 0;
int num_products = 0;

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].id = num_categories;
    num_categories++;
}

void add_product(char* name, int quantity, int price, int category_id) {
    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    products[num_products].price = price;
    products[num_products].category_id = category_id;
    num_products++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%d. %s\n", categories[i].id, categories[i].name);
    }
}

void print_products_by_category(int category_id) {
    printf("Products in category %d:\n", category_id);
    for (int i = 0; i < num_products; i++) {
        if (products[i].category_id == category_id) {
            printf("%s - %d units - $%d\n", products[i].name, products[i].quantity, products[i].price);
        }
    }
}

int main() {
    add_category("Electronics");
    add_category("Clothing");
    add_category("Books");

    add_product("iPhone", 100, 999, 0);
    add_product("Samsung Galaxy", 50, 799, 0);
    add_product("T-Shirt", 200, 19, 1);
    add_product("Harry Potter", 30, 9, 2);

    print_categories();

    print_products_by_category(0);
    print_products_by_category(1);
    print_products_by_category(2);

    return 0;
}