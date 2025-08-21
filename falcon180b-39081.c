//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_EXPENSES 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
} Expense;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_expenses;
    Expense expenses[MAX_EXPENSES];
} Category;

Category categories[MAX_CATEGORIES];
int num_categories;

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_expenses = 0;
    num_categories++;
}

void add_expense(int category_index, char* name, float amount) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category index.\n");
        return;
    }
    if (categories[category_index].num_expenses >= MAX_EXPENSES) {
        printf("Error: Too many expenses in category.\n");
        return;
    }
    strcpy(categories[category_index].expenses[categories[category_index].num_expenses].name, name);
    categories[category_index].expenses[categories[category_index].num_expenses].amount = amount;
    categories[category_index].num_expenses++;
}

void print_category(int category_index) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category index.\n");
        return;
    }
    printf("Category: %s\n", categories[category_index].name);
    for (int i = 0; i < categories[category_index].num_expenses; i++) {
        printf("  Expense: %s - $%.2f\n", categories[category_index].expenses[i].name, categories[category_index].expenses[i].amount);
    }
}

void print_all_categories() {
    for (int i = 0; i < num_categories; i++) {
        printf("Category %d:\n", i);
        print_category(i);
    }
}

int main() {
    add_category("Food");
    add_category("Clothing");
    add_category("Entertainment");
    add_expense(0, "Groceries", 100.00);
    add_expense(0, "Dining Out", 50.00);
    add_expense(1, "Shirt", 20.00);
    add_expense(1, "Pants", 30.00);
    add_expense(2, "Movie Ticket", 10.00);
    print_all_categories();
    return 0;
}