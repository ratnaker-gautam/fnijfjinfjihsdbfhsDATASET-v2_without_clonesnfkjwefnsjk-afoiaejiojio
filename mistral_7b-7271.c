//MISTRAL-7B DATASET v1.0 Category: Expense Tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CATEGORIES 50
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    float amount;
    int category_index;
} ExpenseItem;

typedef struct {
    char name[MAX_NAME_LENGTH];
    ExpenseItem items[MAX_ITEMS];
    int num_items;
} ExpenseCategory;

ExpenseCategory categories[MAX_CATEGORIES];
int num_categories = 0;

void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }

    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
}

void add_item(int category_index, char *name, char *description, float amount) {
    if (categories[category_index].num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached in category.\n");
        return;
    }

    strcpy(categories[category_index].items[categories[category_index].num_items].name, name);
    strcpy(categories[category_index].items[categories[category_index].num_items].description, description);
    categories[category_index].items[categories[category_index].num_items].amount = amount;
    categories[category_index].items[categories[category_index].num_items].category_index = category_index;
    categories[category_index].num_items++;
}

void print_categories() {
    printf("\nCategories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("\n%s:\n", categories[i].name);
        for (int j = 0; j < categories[i].num_items; j++) {
            printf("\n%s: %s - $%.2f", categories[i].items[j].name, categories[i].items[j].description, categories[i].items[j].amount);
        }
    }
}

int main() {
    add_category("Groceries");
    add_category("Rent");
    add_category("Utilities");

    add_item(0, "Milk", "Whole milk", 3.50);
    add_item(0, "Bread", "Whole grain bread", 2.50);
    add_item(0, "Eggs", "Free range eggs", 5.00);

    add_item(1, "Rent", "Monthly rent payment", 1000.00);
    add_item(1, "Electricity", "Monthly electricity bill", 75.00);

    add_item(2, "Water", "Monthly water bill", 35.00);
    add_item(2, "Gas", "Monthly gas bill", 50.00);

    print_categories();

    return 0;
}