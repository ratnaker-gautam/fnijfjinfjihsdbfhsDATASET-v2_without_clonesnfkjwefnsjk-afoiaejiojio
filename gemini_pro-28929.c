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
    int date;
} Expense;

// Function to add an expense to the tracker
void add_expense(Expense *expenses, int *num_expenses, char *description, float amount, int date) {
    // Check if the number of expenses has reached the maximum
    if (*num_expenses == MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    // Copy the description, amount, and date to the new expense
    strcpy(expenses[*num_expenses].description, description);
    expenses[*num_expenses].amount = amount;
    expenses[*num_expenses].date = date;

    // Increment the number of expenses
    (*num_expenses)++;
}

// Function to print the expenses in the tracker
void print_expenses(Expense *expenses, int num_expenses) {
    // Loop through the expenses and print them out
    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%.2f\t%d\n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }
}

// Function to sort the expenses by amount
void sort_expenses(Expense *expenses, int num_expenses) {
    // Bubble sort the expenses by amount
    for (int i = 0; i < num_expenses; i++) {
        for (int j = 0; j < num_expenses - 1; j++) {
            if (expenses[j].amount > expenses[j + 1].amount) {
                Expense temp = expenses[j];
                expenses[j] = expenses[j + 1];
                expenses[j + 1] = temp;
            }
        }
    }
}

// Function to get the total amount of expenses
float get_total_amount(Expense *expenses, int num_expenses) {
    // Loop through the expenses and calculate the total amount
    float total_amount = 0;
    for (int i = 0; i < num_expenses; i++) {
        total_amount += expenses[i].amount;
    }

    return total_amount;
}

// Function to get the average amount of expenses
float get_average_amount(Expense *expenses, int num_expenses) {
    // Calculate the total amount of expenses
    float total_amount = get_total_amount(expenses, num_expenses);

    // Calculate the average amount of expenses
    float average_amount = total_amount / num_expenses;

    return average_amount;
}

// Function to get the most expensive expense
Expense get_most_expensive_expense(Expense *expenses, int num_expenses) {
    // Sort the expenses by amount
    sort_expenses(expenses, num_expenses);

    // Return the most expensive expense
    return expenses[num_expenses - 1];
}

// Function to get the least expensive expense
Expense get_least_expensive_expense(Expense *expenses, int num_expenses) {
    // Sort the expenses by amount
    sort_expenses(expenses, num_expenses);

    // Return the least expensive expense
    return expenses[0];
}

// Main function
int main() {
    // Create an array of expenses
    Expense expenses[MAX_EXPENSES];

    // Initialize the number of expenses to 0
    int num_expenses = 0;

    // Add some expenses to the tracker
    add_expense(expenses, &num_expenses, "Groceries", 100.00, 20230101);
    add_expense(expenses, &num_expenses, "Rent", 1200.00, 20230101);
    add_expense(expenses, &num_expenses, "Utilities", 150.00, 20230101);
    add_expense(expenses, &num_expenses, "Entertainment", 50.00, 20230101);
    add_expense(expenses, &num_expenses, "Transportation", 200.00, 20230101);

    // Print the expenses in the tracker
    printf("Expenses:\n");
    print_expenses(expenses, num_expenses);

    // Sort the expenses by amount
    sort_expenses(expenses, num_expenses);

    // Print the sorted expenses
    printf("\nSorted expenses:\n");
    print_expenses(expenses, num_expenses);

    // Get the total amount of expenses
    float total_amount = get_total_amount(expenses, num_expenses);

    // Get the average amount of expenses
    float average_amount = get_average_amount(expenses, num_expenses);

    // Get the most expensive expense
    Expense most_expensive_expense = get_most_expensive_expense(expenses, num_expenses);

    // Get the least expensive expense
    Expense least_expensive_expense = get_least_expensive_expense(expenses, num_expenses);

    // Print the total amount of expenses
    printf("\nTotal amount: %.2f\n", total_amount);

    // Print the average amount of expenses
    printf("Average amount: %.2f\n", average_amount);

    // Print the most expensive expense
    printf("Most expensive expense: %s\t%.2f\t%d\n", most_expensive_expense.description, most_expensive_expense.amount, most_expensive_expense.date);

    // Print the least expensive expense
    printf("Least expensive expense: %s\t%.2f\t%d\n", least_expensive_expense.description, least_expensive_expense.amount, least_expensive_expense.date);

    return 0;
}