//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Expense structure
typedef struct Expense {
    char* description;
    float amount;
    time_t date;
} Expense;

// Array of expenses
Expense expenses[100];

// Number of expenses
int num_expenses = 0;

// Add an expense
void add_expense(char* description, float amount) {
    // Check if the array is full
    if (num_expenses == 100) {
        printf("Error: The array is full.\n");
        return;
    }

    // Create a new expense
    Expense expense;
    expense.description = description;
    expense.amount = amount;
    expense.date = time(NULL);

    // Add the expense to the array
    expenses[num_expenses++] = expense;
}

// Print the expenses
void print_expenses() {
    // Loop through the expenses
    for (int i = 0; i < num_expenses; i++) {
        // Get the expense
        Expense expense = expenses[i];

        // Print the expense
        printf("%s\t%.2f\t%s\n", expense.description, expense.amount, ctime(&expense.date));
    }
}

// Main function
int main() {
    // Add some expenses
    add_expense("Groceries", 100.00);
    add_expense("Gas", 50.00);
    add_expense("Entertainment", 25.00);

    // Print the expenses
    print_expenses();

    return 0;
}