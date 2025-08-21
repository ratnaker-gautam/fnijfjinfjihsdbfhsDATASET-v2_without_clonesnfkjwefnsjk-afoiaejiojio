//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 50

typedef struct {
    char name[50];
    double amount;
} item_t;

typedef struct {
    char name[50];
    int num_items;
    item_t items[MAX_ITEMS];
} category_t;

category_t categories[MAX_CATEGORIES];
int num_categories;

void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    num_categories++;
}

void add_item(int category_index, char *name, double amount) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category index.\n");
        return;
    }
    if (categories[category_index].num_items >= MAX_ITEMS) {
        printf("Error: Too many items in category.\n");
        return;
    }
    strcpy(categories[category_index].items[categories[category_index].num_items].name, name);
    categories[category_index].items[categories[category_index].num_items].amount = amount;
    categories[category_index].num_items++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s:\n", categories[i].name);
        for (int j = 0; j < categories[i].num_items; j++) {
            printf("- %s: $%.2f\n", categories[i].items[j].name, categories[i].items[j].amount);
        }
    }
}

int main() {
    add_category("Income");
    add_category("Expenses");

    add_item(0, "Salary", 5000.00);
    add_item(1, "Rent", 1000.00);
    add_item(1, "Utilities", 200.00);
    add_item(1, "Groceries", 300.00);
    add_item(1, "Entertainment", 100.00);

    print_categories();

    return 0;
}