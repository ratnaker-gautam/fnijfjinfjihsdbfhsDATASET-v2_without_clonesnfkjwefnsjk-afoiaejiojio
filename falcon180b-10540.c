//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PRODUCTS 100
#define MAX_CATEGORIES 50
#define MAX_SUPPLIERS 50

typedef struct {
    char name[50];
    int id;
    float price;
    int quantity;
    int reorder_level;
    int category_id;
    int supplier_id;
} Product;

typedef struct {
    char name[50];
    int id;
} Category;

typedef struct {
    char name[50];
    int id;
    char address[100];
    char contact[20];
} Supplier;

Product products[MAX_PRODUCTS];
Category categories[MAX_CATEGORIES];
Supplier suppliers[MAX_SUPPLIERS];

int num_products = 0;
int num_categories = 0;
int num_suppliers = 0;

void add_product(Product* product) {
    products[num_products++] = *product;
}

void add_category(Category* category) {
    categories[num_categories++] = *category;
}

void add_supplier(Supplier* supplier) {
    suppliers[num_suppliers++] = *supplier;
}

int main() {
    Product p1 = {"Apple", 1, 0.5, 100, 20, 1, 1};
    Category c1 = {"Fruits", 1};
    Supplier s1 = {"John's Farm", 1, "123 Main St", "555-1234"};

    add_product(&p1);
    add_category(&c1);
    add_supplier(&s1);

    printf("Number of products: %d\n", num_products);
    printf("Number of categories: %d\n", num_categories);
    printf("Number of suppliers: %d\n", num_suppliers);

    return 0;
}