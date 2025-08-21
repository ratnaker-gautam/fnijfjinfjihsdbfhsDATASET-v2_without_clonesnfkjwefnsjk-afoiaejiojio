//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

// Define the maximum number of expenses
#define MAX_EXPENSES 100

// Create a struct to represent an expense
typedef struct Expense {
    char *description;
    double amount;
    time_t date;
} Expense;

// Create an array to store the expenses
Expense expenses[MAX_EXPENSES];

// Initialize the number of expenses to 0
int num_expenses = 0;

// Function to add an expense
void add_expense(char *description, double amount) {
    // Check if the array is full
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: The array is full.\n");
        return;
    }

    // Create a new expense
    Expense expense;
    expense.description = description;
    expense.amount = amount;
    expense.date = time(NULL);

    // Add the expense to the array
    expenses[num_expenses] = expense;
    num_expenses++;
}

// Function to print the expenses
void print_expenses() {
    // Loop through the expenses
    for (int i = 0; i < num_expenses; i++) {
        // Print the expense
        printf("%s: $%.2f (%s)\n", expenses[i].description, expenses[i].amount, ctime(&expenses[i].date));
    }
}

// Function to get the total expenses
double get_total_expenses() {
    // Initialize the total expenses to 0
    double total_expenses = 0;

    // Loop through the expenses
    for (int i = 0; i < num_expenses; i++) {
        // Add the expense to the total expenses
        total_expenses += expenses[i].amount;
    }

    // Return the total expenses
    return total_expenses;
}

// Main function
int main() {
    // Add some expenses
    add_expense("Groceries", 100.00);
    add_expense("Gas", 50.00);
    add_expense("Rent", 1000.00);

    // Print the expenses
    print_expenses();

    // Get the total expenses
    double total_expenses = get_total_expenses();

    // Print the total expenses
    printf("Total expenses: $%.2f\n", total_expenses);

    return 0;
}