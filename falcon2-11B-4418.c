//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold expense details
typedef struct {
    char name[50];
    int amount;
    char description[100];
} Expense;

// Function to add a new expense
void addExpense(Expense *expense, char *name, int amount, char *description) {
    strcpy(expense->name, name);
    expense->amount = amount;
    strcpy(expense->description, description);
}

// Function to display all expenses
void displayExpenses(Expense *expenses, int numExpenses) {
    for (int i = 0; i < numExpenses; i++) {
        printf("%s - $%d - %s\n", expenses[i].name, expenses[i].amount, expenses[i].description);
    }
}

// Function to remove an expense
void removeExpense(Expense *expenses, int numExpenses, char *name) {
    for (int i = 0; i < numExpenses; i++) {
        if (strcmp(expenses[i].name, name) == 0) {
            for (int j = i; j < numExpenses - 1; j++) {
                expenses[j] = expenses[j + 1];
            }
            numExpenses--;
            break;
        }
    }
}

// Function to update an expense
void updateExpense(Expense *expenses, int numExpenses, char *name, int amount, char *description) {
    for (int i = 0; i < numExpenses; i++) {
        if (strcmp(expenses[i].name, name) == 0) {
            expenses[i].amount = amount;
            strcpy(expenses[i].description, description);
            break;
        }
    }
}

int main() {
    Expense expenses[5];

    addExpense(expenses, "Groceries", 50, "Weekly shopping");
    addExpense(expenses, "Rent", 1000, "Monthly rent payment");
    addExpense(expenses, "Utilities", 150, "Monthly utility bills");
    addExpense(expenses, "Car Payment", 350, "Monthly car payment");
    addExpense(expenses, "Insurance", 200, "Monthly insurance premiums");

    printf("Expenses:\n");
    displayExpenses(expenses, 5);

    removeExpense(expenses, 5, "Car Payment");

    printf("Updated Expenses:\n");
    displayExpenses(expenses, 5);

    updateExpense(expenses, 5, "Groceries", 60, "Updated grocery expenses");

    printf("Updated Expenses:\n");
    displayExpenses(expenses, 5);

    return 0;
}