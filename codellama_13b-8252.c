//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: peaceful
/*
 * Unique C Expense Tracker
 *
 * This program allows users to track their expenses and
 * view their spending history.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define struct to store expense information
struct Expense {
    char category[20];
    float amount;
    char date[20];
};

// Function to add a new expense
void addExpense(struct Expense* expenses, int numExpenses, char* category, float amount, char* date) {
    // Check if there is space to add a new expense
    if (numExpenses >= 10) {
        printf("Maximum number of expenses reached.\n");
        return;
    }

    // Add the new expense to the list
    strcpy(expenses[numExpenses].category, category);
    expenses[numExpenses].amount = amount;
    strcpy(expenses[numExpenses].date, date);

    // Increment the number of expenses
    numExpenses++;
}

// Function to view the expense history
void viewExpenses(struct Expense* expenses, int numExpenses) {
    // Check if there are any expenses to view
    if (numExpenses == 0) {
        printf("No expenses to view.\n");
        return;
    }

    // Print the expense history
    for (int i = 0; i < numExpenses; i++) {
        printf("%s: $%.2f on %s\n", expenses[i].category, expenses[i].amount, expenses[i].date);
    }
}

int main() {
    // Define the expense struct
    struct Expense expenses[10];

    // Initialize the number of expenses to 0
    int numExpenses = 0;

    // Add some initial expenses
    addExpense(expenses, numExpenses, "Groceries", 50.00, "2023-03-01");
    addExpense(expenses, numExpenses, "Rent", 1500.00, "2023-03-02");
    addExpense(expenses, numExpenses, "Gas", 30.00, "2023-03-03");

    // View the expense history
    viewExpenses(expenses, numExpenses);

    return 0;
}