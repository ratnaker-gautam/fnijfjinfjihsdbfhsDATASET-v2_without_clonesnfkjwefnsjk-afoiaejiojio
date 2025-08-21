//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: visionary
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
    char category[MAX_NAME_LENGTH];
    double amount;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    Item items[MAX_ITEMS];
} Category;

Category categories[MAX_CATEGORIES];
int num_categories;

void add_category(char* name) {
    num_categories++;
    strcpy(categories[num_categories-1].name, name);
    categories[num_categories-1].num_items = 0;
}

void add_item(char* category_name, char* item_name, double amount) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category_name) == 0) {
            strcpy(categories[i].items[categories[i].num_items].category, category_name);
            strcpy(categories[i].items[categories[i].num_items].name, item_name);
            categories[i].items[categories[i].num_items].amount = amount;
            categories[i].num_items++;
            break;
        }
    }
}

void print_categories() {
    int i;
    for (i = 0; i < num_categories; i++) {
        printf("%s:\n", categories[i].name);
        int j;
        for (j = 0; j < categories[i].num_items; j++) {
            printf("- %s ($%.2f)\n", categories[i].items[j].name, categories[i].items[j].amount);
        }
    }
}

int main() {
    add_category("Income");
    add_item("Income", "Salary", 3000);
    add_item("Income", "Interest", 200);
    add_category("Expenses");
    add_item("Expenses", "Rent", 1000);
    add_item("Expenses", "Groceries", 200);
    add_item("Expenses", "Utilities", 150);
    add_category("Savings");
    add_item("Savings", "Emergency Fund", 500);
    add_item("Savings", "Retirement", 1000);
    print_categories();
    return 0;
}