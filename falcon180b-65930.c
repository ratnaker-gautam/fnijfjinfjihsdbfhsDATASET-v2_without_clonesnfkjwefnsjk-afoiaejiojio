//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 100
#define MAX_EXPENSES 1000
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    double amount;
    int category;
} Expense;

int num_categories = 0;
char categories[MAX_CATEGORIES][MAX_NAME_LENGTH];
int category_map[MAX_CATEGORIES];

int num_expenses = 0;
Expense expenses[MAX_EXPENSES];

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }
    strcpy(categories[num_categories], name);
    category_map[num_categories] = num_categories;
    num_categories++;
}

int get_category_index(char* name) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i], name) == 0) {
            return category_map[i];
        }
    }
    return -1;
}

void add_expense(char* name, double amount, int category) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }
    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].category = category;
    num_expenses++;
}

void print_expenses() {
    printf("Expenses:\n");
    printf("Category\tName\tAmount\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%d\t%s\t%.2f\n", expenses[i].category, expenses[i].name, expenses[i].amount);
    }
}

int main() {
    add_category("Food");
    add_category("Transportation");
    add_category("Entertainment");

    add_expense("Groceries", 100.00, 0);
    add_expense("Gas", 50.00, 1);
    add_expense("Movie Ticket", 10.00, 2);

    print_expenses();

    return 0;
}