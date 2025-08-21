//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: dynamic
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

Category categories[MAX_CATEGORIES];
Product products[MAX_PRODUCTS];

void add_category(char* name) {
    int i;
    for (i = 0; i < MAX_CATEGORIES; i++) {
        if (categories[i].num_products == 0) {
            strcpy(categories[i].name, name);
            break;
        }
    }
}

void add_product(char* name, int quantity, float price) {
    int i, j;
    for (i = 0; i < MAX_CATEGORIES; i++) {
        if (strcmp(categories[i].name, "")!= 0) {
            for (j = 0; j < categories[i].num_products; j++) {
                if (strcmp(products[j].name, name) == 0) {
                    products[j].quantity += quantity;
                    products[j].price = price;
                    return;
                }
            }
            products[categories[i].num_products].name[0] = '\0';
            strcpy(products[categories[i].num_products].name, name);
            products[categories[i].num_products].quantity = quantity;
            products[categories[i].num_products].price = price;
            categories[i].num_products++;
            return;
        }
    }
}

void print_categories() {
    int i;
    for (i = 0; i < MAX_CATEGORIES; i++) {
        if (strcmp(categories[i].name, "")!= 0) {
            printf("%s:\n", categories[i].name);
            int j;
            for (j = 0; j < categories[i].num_products; j++) {
                printf("- %s (%d units, $%.2f)\n", products[j].name, products[j].quantity, products[j].price);
            }
        }
    }
}

int main() {
    add_category("Electronics");
    add_category("Clothing");
    add_product("iPhone X", 10, 999.99);
    add_product("Samsung Galaxy S9", 5, 799.99);
    add_product("T-Shirt", 20, 19.99);
    add_product("Jeans", 15, 49.99);
    print_categories();
    return 0;
}