//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses
#define MAX_EXPENSES 100

// Define the expense structure
typedef struct {
    char description[50];
    float amount;
    char date[11];
} Expense;

// Declare the array of expenses
Expense expenses[MAX_EXPENSES];

// Initialize the number of expenses to 0
int num_expenses = 0;

// Function to add an expense
void add_expense(char *description, float amount, char *date) {
    // Check if the number of expenses has reached the maximum
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    // Copy the description, amount, and date into the expense
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].date, date);

    // Increment the number of expenses
    num_expenses++;
}

// Function to print the expenses
void print_expenses() {
    // Loop through the expenses and print them
    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%.2f\t%s\n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }
}

// Function to get the total expenses
float get_total_expenses() {
    // Initialize the total expenses to 0
    float total_expenses = 0;

    // Loop through the expenses and add them to the total
    for (int i = 0; i < num_expenses; i++) {
        total_expenses += expenses[i].amount;
    }

    // Return the total expenses
    return total_expenses;
}

// Function to get the average expenses
float get_average_expenses() {
    // Get the total expenses
    float total_expenses = get_total_expenses();

    // Return the average expenses
    return total_expenses / num_expenses;
}

// Function to main
int main() {
    // Add some sample expenses
    add_expense("Groceries", 100.00, "2023-01-01");
    add_expense("Rent", 1200.00, "2023-01-05");
    add_expense("Utilities", 200.00, "2023-01-10");
    add_expense("Entertainment", 100.00, "2023-01-15");
    add_expense("Transportation", 200.00, "2023-01-20");

    // Print the expenses
    printf("Expenses:\n");
    print_expenses();

    // Get the total expenses
    float total_expenses = get_total_expenses();

    // Get the average expenses
    float average_expenses = get_average_expenses();

    // Print the total expenses
    printf("Total expenses: %.2f\n", total_expenses);

    // Print the average expenses
    printf("Average expenses: %.2f\n", average_expenses);

    return 0;
}