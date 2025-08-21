//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    char name[20];
    int num_products;
} Category;

Product products[MAX_PRODUCTS];
Category categories[MAX_CATEGORIES];

int num_products = 0;
int num_categories = 0;

void add_product(Product* p) {
    products[num_products++] = *p;
}

void add_category(Category* c) {
    categories[num_categories++] = *c;
}

void print_products() {
    printf("Products:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s - %d units - $%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s - %d products\n", categories[i].name, categories[i].num_products);
    }
}

int main() {
    // Add products
    Product p1 = {"Apple", 50, 0.50};
    Product p2 = {"Banana", 30, 0.25};
    add_product(&p1);
    add_product(&p2);

    // Add categories
    Category c1 = {"Fruits", 2};
    Category c2 = {"Vegetables", 0};
    add_category(&c1);
    add_category(&c2);

    // Print products and categories
    print_products();
    print_categories();

    return 0;
}