//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} item_t;

typedef struct {
    char name[MAX_NAME_LEN];
    item_t items[MAX_ITEMS];
    int num_items;
} category_t;

category_t categories[MAX_CATEGORIES];
int num_categories;

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: too many categories.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
    num_categories++;
}

void add_item(int category_index, char* name, char* value) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: invalid category index.\n");
        return;
    }
    if (categories[category_index].num_items >= MAX_ITEMS) {
        printf("Error: too many items in category.\n");
        return;
    }
    strcpy(categories[category_index].items[categories[category_index].num_items].name, name);
    strcpy(categories[category_index].items[categories[category_index].num_items].value, value);
    categories[category_index].num_items++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i].name);
    }
}

void print_items(int category_index) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: invalid category index.\n");
        return;
    }
    printf("Items in %s:\n", categories[category_index].name);
    for (int i = 0; i < categories[category_index].num_items; i++) {
        printf("%s: %s\n", categories[category_index].items[i].name, categories[category_index].items[i].value);
    }
}

int main() {
    add_category("Income");
    add_item(0, "Salary", "10000");
    add_category("Expenses");
    add_item(1, "Rent", "5000");
    add_item(1, "Utilities", "1000");
    add_item(1, "Groceries", "2000");
    add_category("Savings");
    add_item(2, "Emergency Fund", "3000");
    add_item(2, "Vacation Fund", "2000");
    print_categories();
    print_items(0);
    print_items(1);
    print_items(2);
    return 0;
}