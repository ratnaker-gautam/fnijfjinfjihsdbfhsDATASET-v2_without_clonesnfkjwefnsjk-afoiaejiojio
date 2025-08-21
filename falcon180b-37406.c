//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 50

typedef struct {
    char name[50];
    double amount;
} Item;

typedef struct {
    char name[50];
    int num_items;
    Item items[MAX_ITEMS];
} Category;

void add_item(Category* category, char* name, double amount) {
    if (category->num_items >= MAX_ITEMS) {
        printf("Category is full, cannot add item.\n");
        return;
    }

    strcpy(category->items[category->num_items].name, name);
    category->items[category->num_items].amount = amount;
    category->num_items++;
}

void remove_item(Category* category, int index) {
    if (index >= category->num_items || index < 0) {
        printf("Invalid item index.\n");
        return;
    }

    category->num_items--;
    for (int i = index; i < category->num_items; i++) {
        strcpy(category->items[i].name, category->items[i+1].name);
        category->items[i].amount = category->items[i+1].amount;
    }
}

void print_category(Category* category) {
    printf("Category: %s\n", category->name);
    printf("Items:\n");
    for (int i = 0; i < category->num_items; i++) {
        printf("- %s: $%.2f\n", category->items[i].name, category->items[i].amount);
    }
}

int main() {
    // Initialize categories
    Category categories[MAX_CATEGORIES];
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        strcpy(categories[i].name, "");
        categories[i].num_items = 0;
    }

    // Add items to categories
    add_item(&categories[0], "Rent", 1000.00);
    add_item(&categories[0], "Utilities", 200.00);
    add_item(&categories[1], "Groceries", 300.00);
    add_item(&categories[1], "Dining Out", 100.00);
    add_item(&categories[2], "Car Payment", 300.00);
    add_item(&categories[2], "Gas", 100.00);
    add_item(&categories[3], "Entertainment", 200.00);

    // Print categories
    printf("Personal Finance Planner\n");
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        if (strlen(categories[i].name) > 0) {
            print_category(&categories[i]);
        }
    }

    return 0;
}