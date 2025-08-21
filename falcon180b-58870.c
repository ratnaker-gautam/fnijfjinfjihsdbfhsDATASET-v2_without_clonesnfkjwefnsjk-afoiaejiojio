//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int amount;
} item_t;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    item_t items[MAX_ITEMS];
} category_t;

category_t categories[MAX_CATEGORIES];
int num_categories;

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Cannot add more than %d categories.\n", MAX_CATEGORIES);
        return;
    }
    strncpy(categories[num_categories].name, name, MAX_NAME_LENGTH);
    num_categories++;
}

int find_category(char* name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_item(int category_id, char* name, int amount) {
    category_t* category = &categories[category_id];
    if (category->num_items >= MAX_ITEMS) {
        printf("Error: Cannot add more than %d items to category '%s'.\n", MAX_ITEMS, category->name);
        return;
    }
    strncpy(category->items[category->num_items].name, name, MAX_NAME_LENGTH);
    category->items[category->num_items].amount = amount;
    category->num_items++;
}

void print_item(item_t* item) {
    printf("%s: $%s\n", item->name, item->amount >= 0? "+$" : "");
}

void print_category(category_t* category) {
    printf("Category: %s\n", category->name);
    for (int i = 0; i < category->num_items; i++) {
        print_item(&category->items[i]);
    }
}

void print_categories() {
    for (int i = 0; i < num_categories; i++) {
        print_category(&categories[i]);
    }
}

int main() {
    add_category("Income");
    add_category("Expenses");
    add_item(0, "Salary", 2000);
    add_item(1, "Rent", -800);
    add_item(1, "Utilities", -200);
    add_item(1, "Groceries", -400);
    add_item(0, "Bonus", 500);
    add_item(1, "Phone Bill", -100);
    add_item(1, "Internet Bill", -50);
    add_item(1, "Car Payment", -300);
    add_item(0, "Tax Refund", 1000);
    print_categories();
    return 0;
}