//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100

typedef struct {
    char description[100];
    float amount;
    int category;
} expense;

void add_expense(expense* expenses, int num_expenses, char* desc, float amt, int cat) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }
    strcpy(expenses[num_expenses].description, desc);
    expenses[num_expenses].amount = amt;
    expenses[num_expenses].category = cat;
    num_expenses++;
}

void display_expenses(expense* expenses, int num_expenses) {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%d. %s - $%.2f - %d\n", i+1, expenses[i].description, expenses[i].amount, expenses[i].category);
    }
}

void calculate_total_expenses(expense* expenses, int num_expenses, int cat) {
    float total = 0;
    for (int i = 0; i < num_expenses; i++) {
        if (expenses[i].category == cat) {
            total += expenses[i].amount;
        }
    }
    printf("Total expenses for category %d: $%.2f\n", cat, total);
}

int main() {
    expense expenses[MAX_EXPENSES];
    int num_expenses = 0;

    add_expense(expenses, num_expenses, "Groceries", 50.00, 1);
    add_expense(expenses, num_expenses, "Rent", 800.00, 2);
    add_expense(expenses, num_expenses, "Utilities", 150.00, 3);
    add_expense(expenses, num_expenses, "Entertainment", 75.00, 4);

    display_expenses(expenses, num_expenses);

    calculate_total_expenses(expenses, num_expenses, 1);
    calculate_total_expenses(expenses, num_expenses, 2);
    calculate_total_expenses(expenses, num_expenses, 3);
    calculate_total_expenses(expenses, num_expenses, 4);

    return 0;
}