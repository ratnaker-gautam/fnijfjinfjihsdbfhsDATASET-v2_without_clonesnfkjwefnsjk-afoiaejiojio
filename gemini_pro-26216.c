//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
    char *description;
    float amount;
    char *date;
} Expense;

// Create an array of expenses
Expense expenses[MAX_EXPENSES];

// Initialize the number of expenses to 0
int num_expenses = 0;

// Get the current date
char *get_date() {
    // Allocate memory for the date string
    char *date = malloc(11);

    // Get the current date and time
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);

    // Format the date string
    strftime(date, 11, "%Y-%m-%d", tm);

    // Return the date string
    return date;
}

// Add an expense to the array
void add_expense(char *description, float amount) {
    // Check if the maximum number of expenses has been reached
    if (num_expenses >= MAX_EXPENSES) {
        // Print an error message
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    // Allocate memory for the description and date strings
    expenses[num_expenses].description = malloc(strlen(description) + 1);
    expenses[num_expenses].date = malloc(11);

    // Copy the description and date strings
    strcpy(expenses[num_expenses].description, description);
    strcpy(expenses[num_expenses].date, get_date());

    // Set the amount
    expenses[num_expenses].amount = amount;

    // Increment the number of expenses
    num_expenses++;
}

// Print the expenses
void print_expenses() {
    // Print the header
    printf("Expenses:\n");

    // Loop through the expenses
    for (int i = 0; i < num_expenses; i++) {
        // Print the description, amount, and date
        printf("%s\t%.2f\t%s\n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }

    // Print the total amount
    float total_amount = 0;
    for (int i = 0; i < num_expenses; i++) {
        total_amount += expenses[i].amount;
    }
    printf("Total amount: %.2f\n", total_amount);
}

// Free the memory allocated for the expenses
void free_expenses() {
    // Loop through the expenses
    for (int i = 0; i < num_expenses; i++) {
        // Free the memory allocated for the description and date strings
        free(expenses[i].description);
        free(expenses[i].date);
    }
}

// Main function
int main() {
    // Add some expenses
    add_expense("Groceries", 100.00);
    add_expense("Gas", 50.00);
    add_expense("Rent", 1200.00);

    // Print the expenses
    print_expenses();

    // Free the memory allocated for the expenses
    free_expenses();

    return 0;
}