//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100

typedef struct {
    char description[50];
    float amount;
    char category[50];
} Expense;

Expense expenses[MAX_EXPENSES];
int num_expenses = 0;

void add_expense(char *description, float amount, char *category) {
    if (num_expenses < MAX_EXPENSES) {
        strcpy(expenses[num_expenses].description, description);
        expenses[num_expenses].amount = amount;
        strcpy(expenses[num_expenses].category, category);
        num_expenses++;
    } else {
        printf("Error: Too many expenses. Cannot add new expense.\n");
    }
}

void print_expenses() {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("  %s: $%.2f (%s)\n", expenses[i].description, expenses[i].amount, expenses[i].category);
    }
}

void calculate_totals() {
    float total_amount = 0;
    for (int i = 0; i < num_expenses; i++) {
        total_amount += expenses[i].amount;
    }

    printf("Total expenses: $%.2f\n", total_amount);
}

void sort_expenses_by_amount() {
    for (int i = 0; i < num_expenses - 1; i++) {
        for (int j = i + 1; j < num_expenses; j++) {
            if (expenses[i].amount > expenses[j].amount) {
                Expense temp = expenses[i];
                expenses[i] = expenses[j];
                expenses[j] = temp;
            }
        }
    }
}

void sort_expenses_by_category() {
    for (int i = 0; i < num_expenses - 1; i++) {
        for (int j = i + 1; j < num_expenses; j++) {
            if (strcmp(expenses[i].category, expenses[j].category) > 0) {
                Expense temp = expenses[i];
                expenses[i] = expenses[j];
                expenses[j] = temp;
            }
        }
    }
}

int main() {
    // Add some sample expenses
    add_expense("Groceries", 50.00, "Food");
    add_expense("Gas", 25.00, "Transportation");
    add_expense("Rent", 1000.00, "Housing");
    add_expense("Utilities", 150.00, "Utilities");
    add_expense("Entertainment", 50.00, "Entertainment");

    // Print the expenses
    print_expenses();

    // Calculate the totals
    calculate_totals();

    // Sort the expenses by amount
    sort_expenses_by_amount();
    printf("\nExpenses sorted by amount:\n");
    print_expenses();

    // Sort the expenses by category
    sort_expenses_by_category();
    printf("\nExpenses sorted by category:\n");
    print_expenses();

    return 0;
}