//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 50

typedef struct {
    char name[50];
    float amount;
    int category;
} Item;

typedef struct {
    char name[50];
    int num_items;
    Item items[MAX_ITEMS];
} Category;

void add_item(Item* items, int num_items, char* name, float amount, int category) {
    for (int i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].amount += amount;
            return;
        }
    }
    strcpy(items[num_items].name, name);
    items[num_items].amount = amount;
    items[num_items].category = category;
    num_items++;
}

void add_category(Category* categories, int num_categories, char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
    num_categories++;
}

void print_item(Item item) {
    printf("%s: $%.2f (Category: %d)\n", item.name, item.amount, item.category);
}

void print_category(Category category) {
    printf("Category: %s\n", category.name);
    for (int i = 0; i < category.num_items; i++) {
        print_item(category.items[i]);
    }
}

void print_categories(Category* categories, int num_categories) {
    for (int i = 0; i < num_categories; i++) {
        print_category(categories[i]);
    }
}

int main() {
    Category categories[MAX_CATEGORIES];
    int num_categories = 0;
    add_category(categories, num_categories, "Groceries");
    add_category(categories, num_categories, "Utilities");
    add_category(categories, num_categories, "Entertainment");

    Item items[MAX_ITEMS];
    int num_items = 0;
    add_item(items, num_items, "Milk", 3.99, 0);
    add_item(items, num_items, "Eggs", 2.49, 0);
    add_item(items, num_items, "Bread", 1.99, 0);
    add_item(items, num_items, "Electricity", 50.00, 1);
    add_item(items, num_items, "Water", 25.00, 1);
    add_item(items, num_items, "Netflix", 9.99, 2);

    print_categories(categories, num_categories);

    return 0;
}