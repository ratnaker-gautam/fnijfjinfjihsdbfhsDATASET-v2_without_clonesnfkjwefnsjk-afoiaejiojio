//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUDGET_ITEMS 50
#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    float amount;
} budget_item_t;

typedef struct {
    char name[50];
    int num_items;
    budget_item_t items[MAX_BUDGET_ITEMS];
} budget_category_t;

void add_budget_item(budget_category_t* category, const char* name, float amount) {
    if (category->num_items >= MAX_BUDGET_ITEMS) {
        printf("Error: category is full.\n");
        return;
    }

    budget_item_t item;
    strcpy(item.name, name);
    item.amount = amount;

    memcpy(&category->items[category->num_items], &item, sizeof(budget_item_t));
    category->num_items++;
}

void print_budget_category(const budget_category_t* category) {
    printf("Category: %s\n", category->name);
    printf("Number of items: %d\n", category->num_items);

    for (int i = 0; i < category->num_items; i++) {
        printf("- %s: $%.2f\n", category->items[i].name, category->items[i].amount);
    }
}

void main() {
    // Initialize budget categories
    budget_category_t categories[MAX_CATEGORIES];
    memset(categories, 0, sizeof(categories));

    // Add some categories
    strcpy(categories[0].name, "Food");
    strcpy(categories[1].name, "Housing");
    strcpy(categories[2].name, "Transportation");

    // Add some budget items
    add_budget_item(&categories[0], "Groceries", 200.00);
    add_budget_item(&categories[0], "Eating out", 100.00);

    add_budget_item(&categories[1], "Rent", 800.00);
    add_budget_item(&categories[1], "Utilities", 150.00);

    add_budget_item(&categories[2], "Car payment", 300.00);
    add_budget_item(&categories[2], "Gas", 100.00);

    // Print the budget
    printf("Personal Finance Planner\n");

    for (int i = 0; i < MAX_CATEGORIES; i++) {
        if (categories[i].name[0]!= '\0') {
            print_budget_category(&categories[i]);
        }
    }
}