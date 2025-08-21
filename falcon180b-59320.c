//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 1000
#define MAX_CATEGORIES 100
#define MAX_CATEGORY_NAME_LENGTH 50
#define MAX_ITEM_NAME_LENGTH 100
#define MAX_CATEGORY_COLOR_LENGTH 10

typedef struct {
    char name[MAX_CATEGORY_NAME_LENGTH];
    char color[MAX_CATEGORY_COLOR_LENGTH];
    int count;
} Category;

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    double price;
    char category[MAX_CATEGORY_NAME_LENGTH];
} Item;

Category categories[MAX_CATEGORIES];
Item items[MAX_ITEMS];
int num_categories;
int num_items;

void init() {
    num_categories = 0;
    num_items = 0;
}

void add_category(char* name, char* color) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    strcpy(categories[num_categories].color, color);
    categories[num_categories].count = 0;
    num_categories++;
}

void add_item(char* name, double price, char* category) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    strcpy(items[num_items].name, name);
    items[num_items].price = price;
    strcpy(items[num_items].category, category);
    num_items++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s (%s): %d items\n", categories[i].name, categories[i].color, categories[i].count);
    }
}

void print_items() {
    printf("\nItems:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - %.2f - %s\n", items[i].name, items[i].price, items[i].category);
    }
}

void print_category_stats(char* category) {
    int count = 0;
    double total_price = 0;
    for (int i = 0; i < num_items; i++) {
        if (strcmp(items[i].category, category) == 0) {
            count++;
            total_price += items[i].price;
        }
    }
    printf("\n%s Stats:\n", category);
    printf("Number of items: %d\n", count);
    printf("Total price: %.2f\n", total_price);
}

int main() {
    init();
    add_category("Food", "red");
    add_category("Clothing", "blue");
    add_category("Entertainment", "green");
    add_item("Groceries", 100.00, "Food");
    add_item("Restaurant", 50.00, "Food");
    add_item("Shirt", 20.00, "Clothing");
    add_item("Movie Ticket", 10.00, "Entertainment");
    print_categories();
    print_items();
    print_category_stats("Food");
    return 0;
}