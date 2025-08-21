//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
    char description[50];  // Description of the expense
    float amount;          // Amount of the expense
    char category[20];     // Category of the expense
    char date[11];         // Date of the expense (in the format "dd/mm/yyyy")
} Expense;

// Function to add an expense to the list of expenses
void add_expense(Expense expenses[], int *num_expenses, char *description, float amount, char *category, char *date) {
    // Check if the number of expenses has reached the maximum
    if (*num_expenses >= MAX_EXPENSES) {
        printf("Error: The maximum number of expenses has been reached.\n");
        return;
    }

    // Copy the expense details into the array of expenses
    strcpy(expenses[*num_expenses].description, description);
    expenses[*num_expenses].amount = amount;
    strcpy(expenses[*num_expenses].category, category);
    strcpy(expenses[*num_expenses].date, date);

    // Increment the number of expenses
    (*num_expenses)++;
}

// Function to print the list of expenses
void print_expenses(Expense expenses[], int num_expenses) {
    // Print the header of the table
    printf("%-5s %-20s %-10s %-15s %-10s\n", "No.", "Description", "Amount", "Category", "Date");

    // Print each expense in the table
    for (int i = 0; i < num_expenses; i++) {
        printf("%-5d %-20s %-10.2f %-15s %-10s\n", i + 1, expenses[i].description, expenses[i].amount, expenses[i].category, expenses[i].date);
    }
}

// Function to get the total amount of expenses in a given category
float get_total_amount_by_category(Expense expenses[], int num_expenses, char *category) {
    float total_amount = 0.0;

    // Loop through each expense and add the amount to the total if it matches the given category
    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].category, category) == 0) {
            total_amount += expenses[i].amount;
        }
    }

    return total_amount;
}

// Function to get the most expensive category
char *get_most_expensive_category(Expense expenses[], int num_expenses) {
    // Initialize the most expensive category and the maximum amount to 0
    char *most_expensive_category = NULL;
    float max_amount = 0.0;

    // Loop through each category and find the category with the maximum total amount
    for (int i = 0; i < num_expenses; i++) {
        float total_amount = get_total_amount_by_category(expenses, num_expenses, expenses[i].category);
        if (total_amount > max_amount) {
            most_expensive_category = expenses[i].category;
            max_amount = total_amount;
        }
    }

    return most_expensive_category;
}

// Main function
int main() {
    // Define the array of expenses
    Expense expenses[MAX_EXPENSES];

    // Initialize the number of expenses to 0
    int num_expenses = 0;

    // Add some sample expenses to the array
    add_expense(expenses, &num_expenses, "Groceries", 100.00, "Food", "01/01/2023");
    add_expense(expenses, &num_expenses, "Gas", 50.00, "Transportation", "02/01/2023");
    add_expense(expenses, &num_expenses, "Rent", 1500.00, "Housing", "03/01/2023");
    add_expense(expenses, &num_expenses, "Utilities", 200.00, "Utilities", "04/01/2023");
    add_expense(expenses, &num_expenses, "Entertainment", 50.00, "Entertainment", "05/01/2023");

    // Print the list of expenses
    print_expenses(expenses, num_expenses);

    // Get the total amount of expenses in the "Food" category
    float total_food_expenses = get_total_amount_by_category(expenses, num_expenses, "Food");
    printf("Total amount of food expenses: %.2f\n", total_food_expenses);

    // Get the most expensive category
    char *most_expensive_category = get_most_expensive_category(expenses, num_expenses);
    printf("Most expensive category: %s\n", most_expensive_category);

    return 0;
}