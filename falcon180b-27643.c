//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_CATEGORIES 100

typedef struct {
    int id;
    char name[50];
    float price;
} Product;

typedef struct {
    int id;
    char name[50];
} Category;

Product products[MAX_PRODUCTS];
Category categories[MAX_CATEGORIES];

int num_products = 0;
int num_categories = 0;

void add_product(Product* product) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    products[num_products] = *product;
    num_products++;
}

void add_category(Category* category) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }

    categories[num_categories] = *category;
    num_categories++;
}

void print_products() {
    printf("Products:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d. %s - $%.2f\n", i+1, products[i].name, products[i].price);
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%d. %s\n", i+1, categories[i].name);
    }
}

int main() {
    add_category(&(Category){.id = 1,.name = "Electronics"});
    add_category(&(Category){.id = 2,.name = "Clothing"});

    add_product(&(Product){.id = 1,.name = "iPhone",.price = 999.99});
    add_product(&(Product){.id = 2,.name = "Samsung Galaxy",.price = 799.99});
    add_product(&(Product){.id = 3,.name = "T-Shirt",.price = 19.99});
    add_product(&(Product){.id = 4,.name = "Jeans",.price = 49.99});

    print_categories();
    print_products();

    return 0;
}