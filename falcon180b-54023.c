//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
} expense_item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    expense_item items[MAX_ITEMS];
} expense_category;

void add_item(expense_category* category, char* name, float amount) {
    if (category->num_items >= MAX_ITEMS) {
        printf("Error: category is full\n");
        return;
    }
    strcpy(category->items[category->num_items].name, name);
    category->items[category->num_items].amount = amount;
    category->num_items++;
}

void print_category(expense_category* category) {
    printf("Category: %s\n", category->name);
    printf("Number of items: %d\n", category->num_items);
    for (int i = 0; i < category->num_items; i++) {
        printf("Item %d: %s - $%.2f\n", i+1, category->items[i].name, category->items[i].amount);
    }
}

void main() {
    // Initialize categories
    expense_category categories[MAX_CATEGORIES];
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        strcpy(categories[i].name, "");
        categories[i].num_items = 0;
    }

    // Add expenses to categories
    add_item(&categories[0], "Groceries", 50.00);
    add_item(&categories[0], "Gas", 30.00);
    add_item(&categories[1], "Clothing", 100.00);
    add_item(&categories[1], "Electronics", 200.00);
    add_item(&categories[2], "Dining Out", 75.00);

    // Print categories
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        if (strlen(categories[i].name) > 0) {
            print_category(&categories[i]);
        }
    }
}