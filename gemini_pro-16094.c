//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
    char description[100];
    float amount;
    char date[10];
} Expense;

// Declare the array of expenses
Expense expenses[MAX_EXPENSES];

// Declare the number of expenses
int num_expenses = 0;

// Function to add an expense
void add_expense(char *description, float amount, char *date) {
    // Check if the array of expenses is full
    if (num_expenses == MAX_EXPENSES) {
        printf("Error: The array of expenses is full.\n");
        return;
    }

    // Copy the description, amount, and date into the next available expense
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].date, date);

    // Increment the number of expenses
    num_expenses++;
}

// Function to print the expenses
void print_expenses() {
    // Loop through the array of expenses
    for (int i = 0; i < num_expenses; i++) {
        // Print the description, amount, and date of the expense
        printf("%s\t%.2f\t%s\n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }
}

// Function to get the total amount of expenses
float get_total_amount() {
    // Declare the total amount
    float total_amount = 0.0;

    // Loop through the array of expenses
    for (int i = 0; i < num_expenses; i++) {
        // Add the amount of the expense to the total amount
        total_amount += expenses[i].amount;
    }

    // Return the total amount
    return total_amount;
}

// Main function
int main() {
    // Add some sample expenses
    add_expense("Groceries", 100.00, "2023-03-01");
    add_expense("Gas", 50.00, "2023-03-05");
    add_expense("Entertainment", 25.00, "2023-03-10");

    // Print the expenses
    printf("Expenses:\n");
    print_expenses();

    // Get the total amount of expenses
    float total_amount = get_total_amount();

    // Print the total amount of expenses
    printf("Total amount: %.2f\n", total_amount);

    return 0;
}