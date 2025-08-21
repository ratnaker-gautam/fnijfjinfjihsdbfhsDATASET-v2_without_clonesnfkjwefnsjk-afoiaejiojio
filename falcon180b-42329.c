//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_CHAR 100

typedef struct {
    char name[MAX_CHAR];
    double total;
} category;

typedef struct {
    char name[MAX_CHAR];
    double price;
    char category_name[MAX_CHAR];
} item;

category categories[MAX_CATEGORIES];
item items[MAX_ITEMS];
int num_categories, num_items;

void init() {
    num_categories = 0;
    num_items = 0;
}

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }

    strcpy(categories[num_categories].name, name);
    categories[num_categories].total = 0.0;

    num_categories++;
}

void add_item(char* name, double price, char* category_name) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    items[num_items].price = price;
    strcpy(items[num_items].category_name, category_name);

    int category_index = -1;
    for (int i = 0; i < num_categories; i++) {
        if (!strcmp(categories[i].name, category_name)) {
            category_index = i;
            break;
        }
    }

    if (category_index == -1) {
        add_category(category_name);
        category_index = num_categories - 1;
    }

    categories[category_index].total += price;

    num_items++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: $%.2f\n", categories[i].name, categories[i].total);
    }
}

void print_items() {
    printf("\nItems:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: $%.2f (%s)\n", items[i].name, items[i].price, items[i].category_name);
    }
}

int main() {
    init();

    add_category("Food");
    add_category("Clothing");

    add_item("Apple", 1.00, "Food");
    add_item("Banana", 0.50, "Food");
    add_item("T-Shirt", 20.00, "Clothing");
    add_item("Jeans", 30.00, "Clothing");

    print_categories();
    print_items();

    return 0;
}