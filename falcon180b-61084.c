//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 30
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
} item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    item items[MAX_ITEMS];
} category;

category categories[MAX_CATEGORIES];
int num_categories;

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
    num_categories++;
}

void add_item(int category_index, char* name, float amount) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category index.\n");
        return;
    }
    if (categories[category_index].num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached for category '%s'.\n", categories[category_index].name);
        return;
    }
    strcpy(categories[category_index].items[categories[category_index].num_items].name, name);
    categories[category_index].items[categories[category_index].num_items].amount = amount;
    categories[category_index].num_items++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s (%d items)\n", categories[i].name, categories[i].num_items);
    }
}

void print_items(int category_index) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category index.\n");
        return;
    }
    printf("Items in category '%s':\n", categories[category_index].name);
    for (int i = 0; i < categories[category_index].num_items; i++) {
        printf("%s: $%.2f\n", categories[category_index].items[i].name, categories[category_index].items[i].amount);
    }
}

int main() {
    add_category("Groceries");
    add_category("Entertainment");
    add_item(0, "Milk", 2.99);
    add_item(0, "Bread", 3.49);
    add_item(1, "Movie Ticket", 10.99);
    print_categories();
    print_items(0);
    return 0;
}