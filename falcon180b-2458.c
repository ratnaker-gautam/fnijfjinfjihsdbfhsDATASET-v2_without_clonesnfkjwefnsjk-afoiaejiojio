//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_PRODUCTS 100
#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    float price;
    int quantity;
    bool is_medicine; // true if medicine, false if medical equipment
} Product;

typedef struct {
    char name[20];
    int num_products;
} Category;

Category categories[MAX_CATEGORIES];
Product products[MAX_PRODUCTS];

int num_categories = 0;
int num_products = 0;

void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }

    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_products = 0;

    num_categories++;
}

void add_product(char *name, float price, int quantity, bool is_medicine) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strcpy(products[num_products].name, name);
    products[num_products].price = price;
    products[num_products].quantity = quantity;
    products[num_products].is_medicine = is_medicine;

    int category_index = -1;
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, "Medical Equipment") == 0) {
            category_index = i;
            break;
        }
    }

    if (is_medicine) {
        category_index = 0; // Medicine category is always first
    }

    categories[category_index].num_products++;
    num_products++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: %d products\n", categories[i].name, categories[i].num_products);
    }
}

void search_product(char *name) {
    bool found = false;
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            printf("Product found:\n");
            printf("Name: %s\n", products[i].name);
            printf("Price: $%.2f\n", products[i].price);
            printf("Quantity: %d\n", products[i].quantity);
            printf("Is medicine: %s\n", products[i].is_medicine? "Yes" : "No");

            int category_index = 0;
            for (int j = 0; j < num_categories; j++) {
                if (strcmp(categories[j].name, "Medical Equipment") == 0) {
                    category_index = j;
                    break;
                }
            }

            printf("Category: %s\n", categories[category_index].name);

            found = true;
            break;
        }
    }

    if (!found) {
        printf("Product not found.\n");
    }
}

int main() {
    add_category("Medical Equipment");
    add_category("Medicine");

    add_product("Bandages", 1.50, 100, false);
    add_product("Gauze", 2.00, 50, false);
    add_product("Aspirin", 5.00, 20, true);
    add_product("Thermometer", 10.00, 10, false);

    print_categories();

    search_product("Thermometer");

    return 0;
}