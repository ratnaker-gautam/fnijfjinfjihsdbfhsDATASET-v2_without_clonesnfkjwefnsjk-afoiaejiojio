//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    float amount;
} Expense;

typedef struct {
    char name[50];
    int num_expenses;
    Expense expenses[MAX_EXPENSES];
} Category;

Category categories[MAX_CATEGORIES];
int num_categories;

void add_category(char *name) {
    num_categories++;
    strcpy(categories[num_categories-1].name, name);
    categories[num_categories-1].num_expenses = 0;
}

void add_expense(int category_index, char *name, float amount) {
    categories[category_index].expenses[categories[category_index].num_expenses++] = (Expense) {
       .name = name,
       .amount = amount
    };
}

void print_summary() {
    printf("Summary:\n");
    for (int i = 0; i < num_categories; i++) {
        float total_expenses = 0;
        for (int j = 0; j < categories[i].num_expenses; j++) {
            total_expenses += categories[i].expenses[j].amount;
        }
        printf("Category: %s\n", categories[i].name);
        printf("Total Expenses: $%.2f\n", total_expenses);
        printf("\n");
    }
}

int main() {
    add_category("Food");
    add_category("Clothing");
    add_category("Rent");

    add_expense(0, "Groceries", 100.50);
    add_expense(0, "Fast Food", 25.00);
    add_expense(1, "Shirts", 50.00);
    add_expense(1, "Pants", 75.00);
    add_expense(2, "Apartment Rent", 1000.00);

    print_summary();

    return 0;
}