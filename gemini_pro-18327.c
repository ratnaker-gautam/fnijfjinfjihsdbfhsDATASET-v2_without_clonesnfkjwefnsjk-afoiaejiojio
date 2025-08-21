//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
    char description[100];  // Description of the expense
    float amount;          // Amount of the expense
    char date[11];         // Date of the expense (in "YYYY-MM-DD" format)
} expense_t;

// Function to add a new expense to the array of expenses
void add_expense(expense_t expenses[], int *num_expenses, char *description, float amount, char *date) {
    // Check if the array of expenses is full
    if (*num_expenses >= MAX_EXPENSES) {
        printf("Error: The array of expenses is full. Cannot add any more expenses.\n");
        return;
    }

    // Copy the description, amount, and date of the new expense into the array
    strcpy(expenses[*num_expenses].description, description);
    expenses[*num_expenses].amount = amount;
    strcpy(expenses[*num_expenses].date, date);

    // Increment the number of expenses
    (*num_expenses)++;
}

// Function to print the array of expenses
void print_expenses(expense_t expenses[], int num_expenses) {
    // Loop through the array of expenses and print each expense
    for (int i = 0; i < num_expenses; i++) {
        printf("%s: $%.2f (%s)\n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }
}

// Function to get the total amount of expenses
float get_total_expenses(expense_t expenses[], int num_expenses) {
    // Initialize the total amount to 0
    float total_expenses = 0.0f;

    // Loop through the array of expenses and add each expense to the total
    for (int i = 0; i < num_expenses; i++) {
        total_expenses += expenses[i].amount;
    }

    // Return the total amount of expenses
    return total_expenses;
}

// Function to get the average amount of expenses
float get_average_expenses(expense_t expenses[], int num_expenses) {
    // Get the total amount of expenses
    float total_expenses = get_total_expenses(expenses, num_expenses);

    // Calculate the average amount of expenses
    float average_expenses = total_expenses / num_expenses;

    // Return the average amount of expenses
    return average_expenses;
}

// Function to get the minimum amount of expenses
float get_min_expenses(expense_t expenses[], int num_expenses) {
    // Initialize the minimum amount to the first expense in the array
    float min_expenses = expenses[0].amount;

    // Loop through the array of expenses and find the minimum amount
    for (int i = 1; i < num_expenses; i++) {
        if (expenses[i].amount < min_expenses) {
            min_expenses = expenses[i].amount;
        }
    }

    // Return the minimum amount of expenses
    return min_expenses;
}

// Function to get the maximum amount of expenses
float get_max_expenses(expense_t expenses[], int num_expenses) {
    // Initialize the maximum amount to the first expense in the array
    float max_expenses = expenses[0].amount;

    // Loop through the array of expenses and find the maximum amount
    for (int i = 1; i < num_expenses; i++) {
        if (expenses[i].amount > max_expenses) {
            max_expenses = expenses[i].amount;
        }
    }

    // Return the maximum amount of expenses
    return max_expenses;
}

// Function to main
int main() {
    // Declare an array of expenses
    expense_t expenses[MAX_EXPENSES];

    // Initialize the number of expenses to 0
    int num_expenses = 0;

    // Add some sample expenses to the array
    add_expense(expenses, &num_expenses, "Groceries", 100.0f, "2022-01-01");
    add_expense(expenses, &num_expenses, "Gas", 50.0f, "2022-01-05");
    add_expense(expenses, &num_expenses, "Entertainment", 20.0f, "2022-01-10");

    // Print the array of expenses
    printf("Expenses:\n");
    print_expenses(expenses, num_expenses);

    // Get the total amount of expenses
    float total_expenses = get_total_expenses(expenses, num_expenses);

    // Get the average amount of expenses
    float average_expenses = get_average_expenses(expenses, num_expenses);

    // Get the minimum amount of expenses
    float min_expenses = get_min_expenses(expenses, num_expenses);

    // Get the maximum amount of expenses
    float max_expenses = get_max_expenses(expenses, num_expenses);

    // Print the total, average, minimum, and maximum amounts of expenses
    printf("\nTotal expenses: $%.2f\n", total_expenses);
    printf("Average expenses: $%.2f\n", average_expenses);
    printf("Minimum expenses: $%.2f\n", min_expenses);
    printf("Maximum expenses: $%.2f\n", max_expenses);

    return 0;
}