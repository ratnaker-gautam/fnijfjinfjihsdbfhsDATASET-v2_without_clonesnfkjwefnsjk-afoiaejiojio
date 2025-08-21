//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
    char description[50];
    double amount;
    char category[20];
    char date[11];
} Expense;

// Create an array of expenses
Expense expenses[MAX_EXPENSES];

// Initialize the number of expenses to 0
int num_expenses = 0;

// Function to add an expense
void add_expense(char *description, double amount, char *category, char *date) {
    // Check if the array of expenses is full
    if (num_expenses == MAX_EXPENSES) {
        printf("Error: The array of expenses is full.\n");
        return;
    }

    // Copy the expense data into the array
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].category, category);
    strcpy(expenses[num_expenses].date, date);

    // Increment the number of expenses
    num_expenses++;
}

// Function to print the expenses
void print_expenses() {
    // Print the header
    printf("%-50s %-10s %-20s %-10s\n", "Description", "Amount", "Category", "Date");

    // Print each expense
    for (int i = 0; i < num_expenses; i++) {
        printf("%-50s %-10.2f %-20s %-10s\n", expenses[i].description, expenses[i].amount, expenses[i].category, expenses[i].date);
    }
}

// Function to get the total expenses
double get_total_expenses() {
    // Calculate the total expenses
    double total = 0;
    for (int i = 0; i < num_expenses; i++) {
        total += expenses[i].amount;
    }

    // Return the total expenses
    return total;
}

// Function to get the average expense
double get_average_expense() {
    // Calculate the average expense
    double average = get_total_expenses() / num_expenses;

    // Return the average expense
    return average;
}

// Function to get the maximum expense
double get_max_expense() {
    // Initialize the maximum expense to the first expense
    double max = expenses[0].amount;

    // Loop through the remaining expenses
    for (int i = 1; i < num_expenses; i++) {
        // If the current expense is greater than the maximum expense, update the maximum expense
        if (expenses[i].amount > max) {
            max = expenses[i].amount;
        }
    }

    // Return the maximum expense
    return max;
}

// Function to get the minimum expense
double get_min_expense() {
    // Initialize the minimum expense to the first expense
    double min = expenses[0].amount;

    // Loop through the remaining expenses
    for (int i = 1; i < num_expenses; i++) {
        // If the current expense is less than the minimum expense, update the minimum expense
        if (expenses[i].amount < min) {
            min = expenses[i].amount;
        }
    }

    // Return the minimum expense
    return min;
}

// Main function
int main() {
    // Add some sample expenses
    add_expense("Groceries", 100.00, "Food", "2023-01-01");
    add_expense("Gas", 50.00, "Transportation", "2023-01-05");
    add_expense("Entertainment", 20.00, "Entertainment", "2023-01-10");
    add_expense("Clothing", 30.00, "Clothing", "2023-01-15");
    add_expense("Utilities", 150.00, "Utilities", "2023-01-20");

    // Print the expenses
    print_expenses();

    // Get the total expenses
    double total_expenses = get_total_expenses();

    // Get the average expense
    double average_expense = get_average_expense();

    // Get the maximum expense
    double max_expense = get_max_expense();

    // Get the minimum expense
    double min_expense = get_min_expense();

    // Print the summary
    printf("\nTotal expenses: $%.2f\n", total_expenses);
    printf("Average expense: $%.2f\n", average_expense);
    printf("Maximum expense: $%.2f\n", max_expense);
    printf("Minimum expense: $%.2f\n", min_expense);

    return 0;
}