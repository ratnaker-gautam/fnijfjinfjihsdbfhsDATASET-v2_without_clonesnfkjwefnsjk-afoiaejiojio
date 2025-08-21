//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: single-threaded
/*
 * A simple expense tracker program
 */

#include <stdio.h>

// Struct to represent an expense
typedef struct {
    char category[50];
    char description[50];
    double amount;
} expense;

// Array to store all expenses
expense expenses[100];

// Function to add an expense
void add_expense(expense new_expense) {
    // Check if there is space to add the expense
    if (sizeof(expenses) / sizeof(expenses[0]) < 100) {
        // Add the expense to the array
        expenses[sizeof(expenses) / sizeof(expenses[0])] = new_expense;
    } else {
        // Handle the error case
        printf("Error: Cannot add expense, array is full.\n");
    }
}

// Function to print all expenses
void print_expenses() {
    // Loop through all expenses and print them
    for (int i = 0; i < sizeof(expenses) / sizeof(expenses[0]); i++) {
        printf("%s: %s - $%.2f\n", expenses[i].category, expenses[i].description, expenses[i].amount);
    }
}

int main() {
    // Add some sample expenses
    expense expense1 = {"Food", "Lunch at McDonald's", 15.99};
    expense expense2 = {"Groceries", "Apples and Bananas", 12.99};
    expense expense3 = {"Transportation", "Bus fare", 2.50};
    add_expense(expense1);
    add_expense(expense2);
    add_expense(expense3);

    // Print all expenses
    print_expenses();

    return 0;
}