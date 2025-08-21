//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double amount;
} item_t;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    item_t items[MAX_ITEMS];
} category_t;

category_t categories[MAX_CATEGORIES];
int num_categories;

void add_category() {
    num_categories++;
}

void remove_category() {
    num_categories--;
}

void add_item(int category_index, char* name, double amount) {
    category_t* category = &categories[category_index];
    item_t* item = &category->items[category->num_items];
    strncpy(item->name, name, MAX_NAME_LENGTH);
    item->amount = amount;
    category->num_items++;
}

void remove_item(int category_index, int item_index) {
    category_t* category = &categories[category_index];
    category->num_items--;
    for (int i = item_index; i < category->num_items; i++) {
        item_t temp = category->items[i];
        category->items[i] = category->items[i+1];
        category->items[i+1] = temp;
    }
}

void print_categories() {
    for (int i = 0; i < num_categories; i++) {
        printf("%d. %s\n", i+1, categories[i].name);
    }
}

void print_items(int category_index) {
    category_t* category = &categories[category_index];
    printf("Items in %s:\n", category->name);
    for (int i = 0; i < category->num_items; i++) {
        printf("%d. %s: $%.2f\n", i+1, category->items[i].name, category->items[i].amount);
    }
}

int main() {
    add_category();
    strncpy(categories[0].name, "Groceries", MAX_NAME_LENGTH);
    add_item(0, "Milk", 2.99);
    add_item(0, "Eggs", 1.99);
    add_item(0, "Bread", 3.49);
    print_categories();
    print_items(0);
    remove_item(0, 1);
    print_items(0);
    remove_category();
    return 0;
}