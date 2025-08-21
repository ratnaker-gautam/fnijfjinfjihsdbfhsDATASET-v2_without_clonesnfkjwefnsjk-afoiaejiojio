//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
    char description[50];
    float amount;
    char date[11];
} Expense;

// Declare an array of expenses
Expense expenses[MAX_EXPENSES];

// Declare the number of expenses that have been tracked
int num_expenses = 0;

// Function to add an expense to the array
void add_expense(char *description, float amount, char *date) {
    // Check if the array is full
    if (num_expenses == MAX_EXPENSES) {
        printf("Error: The expense array is full.\n");
        return;
    }

    // Copy the description, amount, and date into the array
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].date, date);

    // Increment the number of expenses
    num_expenses++;
}

// Function to print the expenses in the array
void print_expenses() {
    // Iterate over the array of expenses
    for (int i = 0; i < num_expenses; i++) {
        // Print the description, amount, and date of each expense
        printf("%s\t%f\t%s\n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }
}

// Function to get the total amount of expenses
float get_total_expenses() {
    // Declare a variable to store the total amount of expenses
    float total_expenses = 0.0;

    // Iterate over the array of expenses
    for (int i = 0; i < num_expenses; i++) {
        // Add the amount of each expense to the total amount of expenses
        total_expenses += expenses[i].amount;
    }

    // Return the total amount of expenses
    return total_expenses;
}

// Function to get the average amount of expenses
float get_average_expenses() {
    // Declare a variable to store the average amount of expenses
    float average_expenses = 0.0;

    // Check if there are any expenses
    if (num_expenses == 0) {
        printf("Error: There are no expenses to average.\n");
        return 0.0;
    }

    // Calculate the average amount of expenses
    average_expenses = get_total_expenses() / num_expenses;

    // Return the average amount of expenses
    return average_expenses;
}

// Function to get the maximum amount of expenses
float get_max_expenses() {
    // Declare a variable to store the maximum amount of expenses
    float max_expenses = 0.0;

    // Iterate over the array of expenses
    for (int i = 0; i < num_expenses; i++) {
        // If the amount of the current expense is greater than the maximum amount of expenses, update the maximum amount of expenses
        if (expenses[i].amount > max_expenses) {
            max_expenses = expenses[i].amount;
        }
    }

    // Return the maximum amount of expenses
    return max_expenses;
}

// Function to get the minimum amount of expenses
float get_min_expenses() {
    // Declare a variable to store the minimum amount of expenses
    float min_expenses = 0.0;

    // Iterate over the array of expenses
    for (int i = 0; i < num_expenses; i++) {
        // If the amount of the current expense is less than the minimum amount of expenses, update the minimum amount of expenses
        if (expenses[i].amount < min_expenses) {
            min_expenses = expenses[i].amount;
        }
    }

    // Return the minimum amount of expenses
    return min_expenses;
}

// Function to get the expense with the highest amount
Expense get_highest_expense() {
    // Declare a variable to store the expense with the highest amount
    Expense highest_expense;

    // Iterate over the array of expenses
    for (int i = 0; i < num_expenses; i++) {
        // If the amount of the current expense is greater than the amount of the highest expense, update the highest expense
        if (expenses[i].amount > highest_expense.amount) {
            highest_expense = expenses[i];
        }
    }

    // Return the expense with the highest amount
    return highest_expense;
}

// Function to get the expense with the lowest amount
Expense get_lowest_expense() {
    // Declare a variable to store the expense with the lowest amount
    Expense lowest_expense;

    // Iterate over the array of expenses
    for (int i = 0; i < num_expenses; i++) {
        // If the amount of the current expense is less than the amount of the lowest expense, update the lowest expense
        if (expenses[i].amount < lowest_expense.amount) {
            lowest_expense = expenses[i];
        }
    }

    // Return the expense with the lowest amount
    return lowest_expense;
}

// Main function
int main() {
    // Declare some expenses
    Expense expense1 = {"Rent", 1000.0, "2023-01-01"};
    Expense expense2 = {"Groceries", 200.0, "2023-01-02"};
    Expense expense3 = {"Gas", 50.0, "2023-01-03"};

    // Add the expenses to the array
    add_expense(expense1.description, expense1.amount, expense1.date);
    add_expense(expense2.description, expense2.amount, expense2.date);
    add_expense(expense3.description, expense3.amount, expense3.date);

    // Print the expenses
    printf("Expenses:\n");
    print_expenses();

    // Get the total amount of expenses
    float total_expenses = get_total_expenses();

    // Get the average amount of expenses
    float average_expenses = get_average_expenses();

    // Get the maximum amount of expenses
    float max_expenses = get_max_expenses();

    // Get the minimum amount of expenses
    float min_expenses = get_min_expenses();

    // Get the expense with the highest amount
    Expense highest_expense = get_highest_expense();

    // Get the expense with the lowest amount
    Expense lowest_expense = get_lowest_expense();

    // Print the total amount of expenses
    printf("Total expenses: %f\n", total_expenses);

    // Print the average amount of expenses
    printf("Average expenses: %f\n", average_expenses);

    // Print the maximum amount of expenses
    printf("Maximum expenses: %f\n", max_expenses);

    // Print the minimum amount of expenses
    printf("Minimum expenses: %f\n", min_expenses);

    // Print the expense with the highest amount
    printf("Highest expense: %s\t%f\t%s\n", highest_expense.description, highest_expense.amount, highest_expense.date);

    // Print the expense with the lowest amount
    printf("Lowest expense: %s\t%f\t%s\n", lowest_expense.description, lowest_expense.amount, lowest_expense.date);

    return 0;
}