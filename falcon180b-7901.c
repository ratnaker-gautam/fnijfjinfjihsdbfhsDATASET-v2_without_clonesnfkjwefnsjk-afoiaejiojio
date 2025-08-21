//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 50
#define MAX_EXPENSES 500
#define MAX_CATEGORY_LENGTH 20
#define MAX_EXPENSE_LENGTH 80

typedef struct {
    char name[MAX_CATEGORY_LENGTH];
    int count;
} Category;

typedef struct {
    char name[MAX_EXPENSE_LENGTH];
    float amount;
    int category;
} Expense;

int num_categories = 0;
Category categories[MAX_CATEGORIES];

int num_expenses = 0;
Expense expenses[MAX_EXPENSES];

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].count = 0;
    num_categories++;
}

int get_category_index(char* name) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    add_category(name);
    return num_categories - 1;
}

void add_expense(char* name, float amount, int category) {
    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].category = category;
    num_expenses++;
}

void print_categories() {
    printf("Categories:\n");
    int i;
    for (i = 0; i < num_categories; i++) {
        printf("%d. %s (%d expenses)\n", i+1, categories[i].name, categories[i].count);
    }
}

void print_expenses(int category) {
    printf("Expenses in category '%s':\n", categories[category].name);
    int i;
    for (i = 0; i < num_expenses; i++) {
        if (expenses[i].category == category) {
            printf("%s: $%.2f\n", expenses[i].name, expenses[i].amount);
        }
    }
}

int main() {
    add_category("Food");
    add_category("Clothing");
    add_category("Entertainment");

    add_expense("Groceries", 50.00, 0);
    add_expense("Restaurant", 25.00, 0);
    add_expense("Movies", 10.00, 2);

    print_categories();

    print_expenses(0);
    print_expenses(1);
    print_expenses(2);

    return 0;
}