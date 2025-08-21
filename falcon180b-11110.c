//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_CATEGORY_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    char category[MAX_CATEGORY_LEN];
    float amount;
    int date;
} Expense;

void add_expense(Expense *expenses, int num_expenses, char *name, char *category, float amount, int date) {
    if (num_expenses >= MAX_ITEMS) {
        printf("Error: Cannot add more expenses. Maximum limit reached.\n");
        return;
    }

    strncpy(expenses[num_expenses].name, name, MAX_NAME_LEN);
    strncpy(expenses[num_expenses].category, category, MAX_CATEGORY_LEN);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].date = date;

    num_expenses++;
}

void display_expenses(Expense *expenses, int num_expenses) {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("Name: %s\n", expenses[i].name);
        printf("Category: %s\n", expenses[i].category);
        printf("Amount: $%.2f\n", expenses[i].amount);
        printf("Date: %d\n\n", expenses[i].date);
    }
}

int main() {
    Expense expenses[MAX_ITEMS];
    int num_expenses = 0;

    add_expense(expenses, num_expenses, "Groceries", "Food", 50.00, 20220101);
    add_expense(expenses, num_expenses, "Rent", "Housing", 1000.00, 20220105);
    add_expense(expenses, num_expenses, "Internet", "Utilities", 75.00, 20220110);
    add_expense(expenses, num_expenses, "Gas", "Transportation", 40.00, 20220115);
    add_expense(expenses, num_expenses, "Phone Bill", "Utilities", 50.00, 20220120);

    display_expenses(expenses, num_expenses);

    return 0;
}