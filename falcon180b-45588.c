//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CATEGORIES 10
#define MAX_NAME 50
#define MAX_DESCRIPTION 100

typedef struct {
    char name[MAX_NAME];
    char description[MAX_DESCRIPTION];
    int quantity;
    double price;
    int category;
} product;

typedef struct {
    char name[MAX_NAME];
    int count;
} category;

category categories[MAX_CATEGORIES];
product products[MAX_PRODUCTS];
int num_categories = 0;
int num_products = 0;

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].count = 0;
    num_categories++;
}

void add_product(char* name, char* description, int quantity, double price, int category) {
    strcpy(products[num_products].name, name);
    strcpy(products[num_products].description, description);
    products[num_products].quantity = quantity;
    products[num_products].price = price;
    products[num_products].category = category;
    categories[category - 1].count++;
    num_products++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: %d products\n", categories[i].name, categories[i].count);
    }
}

void search_category(int category) {
    int count = 0;
    printf("Products in category '%s':\n", categories[category - 1].name);
    for (int i = 0; i < num_products; i++) {
        if (products[i].category == category) {
            printf("%s - $%.2f - %d in stock\n", products[i].name, products[i].price, products[i].quantity);
            count++;
        }
    }
    if (count == 0) {
        printf("No products found.\n");
    }
}

int main() {
    add_category("Electronics");
    add_category("Clothing");
    add_category("Books");

    add_product("iPhone", "Apple iPhone 12", 100, 999.99, 1);
    add_product("Samsung Galaxy S21", "Samsung Android Phone", 50, 799.99, 1);
    add_product("T-Shirt", "Plain White T-Shirt", 200, 9.99, 2);
    add_product("Harry Potter and the Philosopher's Stone", "First book in the Harry Potter series", 30, 7.99, 3);

    print_categories();

    search_category(1);
    search_category(2);
    search_category(3);

    return 0;
}