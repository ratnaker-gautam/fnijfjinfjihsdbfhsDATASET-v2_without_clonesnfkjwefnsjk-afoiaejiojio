//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char category[MAX_NAME_LENGTH];
    float amount;
} item_t;

typedef struct {
    char name[MAX_NAME_LENGTH];
    item_t items[MAX_ITEMS];
    int num_items;
} category_t;

category_t categories[MAX_CATEGORIES];

void add_item(category_t* category, char* name, char* category_name, float amount) {
    item_t* new_item = &category->items[category->num_items];
    strcpy(new_item->name, name);
    strcpy(new_item->category, category_name);
    new_item->amount = amount;
    category->num_items++;
}

void print_category(category_t* category) {
    printf("Category: %s\n", category->name);
    for (int i = 0; i < category->num_items; i++) {
        item_t* item = &category->items[i];
        printf("  %s - $%.2f (%s)\n", item->name, item->amount, item->category);
    }
}

void main() {
    // Initialize categories
    strcpy(categories[0].name, "Income");
    strcpy(categories[1].name, "Expenses");

    // Add income items
    add_item(&categories[0], "Salary", "Income", 3000);
    add_item(&categories[0], "Interest", "Income", 100);

    // Add expense items
    add_item(&categories[1], "Rent", "Expenses", 1000);
    add_item(&categories[1], "Utilities", "Expenses", 200);
    add_item(&categories[1], "Groceries", "Expenses", 300);
    add_item(&categories[1], "Entertainment", "Expenses", 100);

    // Print categories
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        if (categories[i].num_items > 0) {
            print_category(&categories[i]);
        }
    }
}