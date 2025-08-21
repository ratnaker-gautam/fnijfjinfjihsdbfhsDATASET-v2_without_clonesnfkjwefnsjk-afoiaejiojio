//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct expense {
    char description[50];
    float amount;
    char date[11];
} expense;

// Function to add an expense to the expense tracker
void add_expense(expense *expenses, int *num_expenses) {
    // Get the expense details from the user
    printf("Enter the description of the expense: ");
    scanf(" %[^\n]s", expenses[*num_expenses].description);
    printf("Enter the amount of the expense: ");
    scanf(" %f", &expenses[*num_expenses].amount);
    printf("Enter the date of the expense (YYYY-MM-DD): ");
    scanf(" %s", expenses[*num_expenses].date);

    // Increment the number of expenses
    (*num_expenses)++;
}

// Function to print the expenses in the expense tracker
void print_expenses(expense *expenses, int num_expenses) {
    // Print the header
    printf("%-50s%-10s%-11s\n", "Description", "Amount", "Date");

    // Print each expense
    for (int i = 0; i < num_expenses; i++) {
        printf("%-50s%-10.2f%-11s\n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }
}

// Function to get the total amount of expenses
float get_total_expenses(expense *expenses, int num_expenses) {
    float total = 0;

    // Add up the amount of each expense
    for (int i = 0; i < num_expenses; i++) {
        total += expenses[i].amount;
    }

    return total;
}

// Main function
int main() {
    // Define an array of expenses
    expense expenses[MAX_EXPENSES];

    // Initialize the number of expenses to 0
    int num_expenses = 0;

    // Get the expenses from the user
    int choice;
    do {
        // Display the menu
        printf("\n1. Add an expense\n2. Print the expenses\n3. Get the total amount of expenses\n4. Quit\n");
        printf("Enter your choice: ");
        scanf(" %d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                // Add an expense
                add_expense(expenses, &num_expenses);
                break;
            case 2:
                // Print the expenses
                print_expenses(expenses, num_expenses);
                break;
            case 3:
                // Get the total amount of expenses
                float total = get_total_expenses(expenses, num_expenses);
                printf("The total amount of expenses is: %.2f\n", total);
                break;
            case 4:
                // Quit the program
                break;
            default:
                // Invalid choice
                printf("Invalid choice. Please enter a number between 1 and 4.\n");
        }
    } while (choice != 4);

    return 0;
}