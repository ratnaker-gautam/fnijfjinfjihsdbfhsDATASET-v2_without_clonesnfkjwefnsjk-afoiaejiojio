//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000
#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    float amount;
} item_t;

typedef struct {
    char name[MAX_LENGTH];
    item_t items[MAX_ITEMS];
    int num_items;
} category_t;

int num_categories = 0;
category_t categories[MAX_CATEGORIES];

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
    num_categories++;
}

void add_item(int category_index, char* name, float amount) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category.\n");
        return;
    }
    if (categories[category_index].num_items >= MAX_ITEMS) {
        printf("Error: Too many items.\n");
        return;
    }
    strcpy(categories[category_index].items[categories[category_index].num_items].name, name);
    categories[category_index].items[categories[category_index].num_items].amount = amount;
    categories[category_index].num_items++;
}

void display_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%d. %s\n", i, categories[i].name);
    }
}

void display_items(int category_index) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category.\n");
        return;
    }
    printf("Items in category '%s':\n", categories[category_index].name);
    for (int i = 0; i < categories[category_index].num_items; i++) {
        printf("%d. %s - $%.2f\n", i, categories[category_index].items[i].name, categories[category_index].items[i].amount);
    }
}

void main() {
    add_category("Groceries");
    add_category("Entertainment");
    add_item(0, "Milk", 3.99);
    add_item(0, "Bread", 2.50);
    add_item(1, "Movie Ticket", 10.00);
    display_categories();
    display_items(0);
    display_items(1);
}