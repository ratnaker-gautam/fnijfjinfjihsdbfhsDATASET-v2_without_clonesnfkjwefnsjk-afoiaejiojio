//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
    char description[50];
    float amount;
    char date[11];
} Expense;

// Create an array of expenses
Expense expenses[MAX_EXPENSES];

// Initialize the number of expenses to 0
int num_expenses = 0;

// Add an expense to the array
void add_expense(char *description, float amount, char *date) {
    // Check if the array is full
    if (num_expenses == MAX_EXPENSES) {
        printf("Error: The array of expenses is full.\n");
        return;
    }

    // Copy the description, amount, and date to the array
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].date, date);

    // Increment the number of expenses
    num_expenses++;
}

// Print the expenses in the array
void print_expenses() {
    // Print the header
    printf("Expenses:\n");
    printf("---------------------------------------------------\n");
    printf("%-50s%-10s%-10s\n", "Description", "Amount", "Date");

    // Print each expense
    for (int i = 0; i < num_expenses; i++) {
        printf("%-50s%-10.2f%-10s\n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }

    // Print the footer
    printf("---------------------------------------------------\n");
}

// Get the total amount of expenses
float get_total_expenses() {
    float total = 0;

    // Add up the amounts of all the expenses
    for (int i = 0; i < num_expenses; i++) {
        total += expenses[i].amount;
    }

    return total;
}

// Get the average amount of expenses
float get_average_expenses() {
    float average = 0;

    // Check if there are any expenses
    if (num_expenses == 0) {
        return 0;
    }

    // Calculate the average amount
    average = get_total_expenses() / num_expenses;

    return average;
}

// Get the maximum amount of expenses
float get_max_expenses() {
    float max = 0;

    // Find the maximum amount
    for (int i = 0; i < num_expenses; i++) {
        if (expenses[i].amount > max) {
            max = expenses[i].amount;
        }
    }

    return max;
}

// Get the minimum amount of expenses
float get_min_expenses() {
    float min = 0;

    // Find the minimum amount
    for (int i = 0; i < num_expenses; i++) {
        if (expenses[i].amount < min) {
            min = expenses[i].amount;
        }
    }

    return min;
}

// Main function
int main() {
    // Add some expenses to the array
    add_expense("Groceries", 50.00, "2023-01-01");
    add_expense("Rent", 1000.00, "2023-01-05");
    add_expense("Utilities", 150.00, "2023-01-10");
    add_expense("Transportation", 200.00, "2023-01-15");
    add_expense("Entertainment", 100.00, "2023-01-20");

    // Print the expenses
    print_expenses();

    // Get the total amount of expenses
    float total = get_total_expenses();
    printf("Total expenses: %.2f\n", total);

    // Get the average amount of expenses
    float average = get_average_expenses();
    printf("Average expenses: %.2f\n", average);

    // Get the maximum amount of expenses
    float max = get_max_expenses();
    printf("Maximum expenses: %.2f\n", max);

    // Get the minimum amount of expenses
    float min = get_min_expenses();
    printf("Minimum expenses: %.2f\n", min);

    return 0;
}