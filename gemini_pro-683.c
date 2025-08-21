//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
    char description[100];
    float amount;
    char date[11];
} Expense;

// Declare an array of expenses
Expense expenses[MAX_EXPENSES];

// Declare the number of expenses that have been entered
int numExpenses = 0;

// Function to add an expense to the array
void addExpense(char *description, float amount, char *date) {
    // Check if the array is full
    if (numExpenses == MAX_EXPENSES) {
        printf("Error: The array of expenses is full.\n");
        return;
    }

    // Add the expense to the array
    strcpy(expenses[numExpenses].description, description);
    expenses[numExpenses].amount = amount;
    strcpy(expenses[numExpenses].date, date);

    // Increment the number of expenses
    numExpenses++;
}

// Function to print the expenses in the array
void printExpenses() {
    // Print the header
    printf("%-5s %-20s %-10s %-10s\n", "ID", "Description", "Amount", "Date");

    // Print the expenses
    for (int i = 0; i < numExpenses; i++) {
        printf("%-5d %-20s %-10.2f %-10s\n", i + 1, expenses[i].description, expenses[i].amount, expenses[i].date);
    }
}

// Function to get the total amount of expenses
float getTotalAmount() {
    float totalAmount = 0;

    // Calculate the total amount
    for (int i = 0; i < numExpenses; i++) {
        totalAmount += expenses[i].amount;
    }

    // Return the total amount
    return totalAmount;
}

// Function to get the average amount of expenses
float getAverageAmount() {
    float averageAmount = 0;

    // Calculate the average amount
    if (numExpenses > 0) {
        averageAmount = getTotalAmount() / numExpenses;
    }

    // Return the average amount
    return averageAmount;
}

// Function to get the maximum amount of expenses
float getMaxAmount() {
    float maxAmount = 0;

    // Calculate the maximum amount
    for (int i = 0; i < numExpenses; i++) {
        if (expenses[i].amount > maxAmount) {
            maxAmount = expenses[i].amount;
        }
    }

    // Return the maximum amount
    return maxAmount;
}

// Function to get the minimum amount of expenses
float getMinAmount() {
    float minAmount = 0;

    // Calculate the minimum amount
    for (int i = 0; i < numExpenses; i++) {
        if (expenses[i].amount < minAmount) {
            minAmount = expenses[i].amount;
        }
    }

    // Return the minimum amount
    return minAmount;
}

// Function to get the most expensive expense
Expense getMostExpensiveExpense() {
    Expense mostExpensiveExpense;

    // Calculate the most expensive expense
    for (int i = 0; i < numExpenses; i++) {
        if (expenses[i].amount > mostExpensiveExpense.amount) {
            mostExpensiveExpense = expenses[i];
        }
    }

    // Return the most expensive expense
    return mostExpensiveExpense;
}

// Function to get the least expensive expense
Expense getLeastExpensiveExpense() {
    Expense leastExpensiveExpense;

    // Calculate the least expensive expense
    for (int i = 0; i < numExpenses; i++) {
        if (expenses[i].amount < leastExpensiveExpense.amount) {
            leastExpensiveExpense = expenses[i];
        }
    }

    // Return the least expensive expense
    return leastExpensiveExpense;
}

// Function to main
int main() {
    // Add some expenses to the array
    addExpense("Groceries", 100.00, "2023-01-01");
    addExpense("Rent", 1200.00, "2023-01-05");
    addExpense("Utilities", 200.00, "2023-01-10");
    addExpense("Gas", 50.00, "2023-01-15");
    addExpense("Entertainment", 100.00, "2023-01-20");

    // Print the expenses
    printExpenses();

    // Get the total amount of expenses
    float totalAmount = getTotalAmount();
    printf("Total amount: %.2f\n", totalAmount);

    // Get the average amount of expenses
    float averageAmount = getAverageAmount();
    printf("Average amount: %.2f\n", averageAmount);

    // Get the maximum amount of expenses
    float maxAmount = getMaxAmount();
    printf("Maximum amount: %.2f\n", maxAmount);

    // Get the minimum amount of expenses
    float minAmount = getMinAmount();
    printf("Minimum amount: %.2f\n", minAmount);

    // Get the most expensive expense
    Expense mostExpensiveExpense = getMostExpensiveExpense();
    printf("Most expensive expense: %s (%.2f)\n", mostExpensiveExpense.description, mostExpensiveExpense.amount);

    // Get the least expensive expense
    Expense leastExpensiveExpense = getLeastExpensiveExpense();
    printf("Least expensive expense: %s (%.2f)\n", leastExpensiveExpense.description, leastExpensiveExpense.amount);

    return 0;
}