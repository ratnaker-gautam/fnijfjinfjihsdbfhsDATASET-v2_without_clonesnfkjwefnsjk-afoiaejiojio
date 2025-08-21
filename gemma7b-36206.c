//Gemma-7B DATASET v1.0 Category: Expense Tracker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define an array of structures to store expense data
typedef struct Expense {
    char name[50];
    double amount;
    char category[50];
} Expense;

// Function to compare expenses by name
int compareExpensesByName(Expense a, Expense b) {
    return strcmp(a.name, b.name);
}

// Function to compare expenses by category
int compareExpensesByCategory(Expense a, Expense b) {
    return strcmp(a.category, b.category);
}

// Function to calculate total expense
double calculateTotalExpense(Expense *expenses, int numExpenses) {
    double totalExpense = 0.0;
    for (int i = 0; i < numExpenses; i++) {
        totalExpense += expenses[i].amount;
    }
    return totalExpense;
}

// Function to calculate average expense
double calculateAverageExpense(Expense *expenses, int numExpenses) {
    double totalExpense = calculateTotalExpense(expenses, numExpenses);
    double averageExpense = totalExpense / numExpenses;
    return averageExpense;
}

int main() {
    // Create an array of expenses
    Expense expenses[] = {
        {"Groceries", 50.0, "Food"},
        {"Rent", 1000.0, "Housing"},
        {"Utilities", 150.0, "Utilities"},
        {"Eating out", 200.0, "Food"},
        {"Transportation", 50.0, "Transportation"}
    };

    // Calculate the total expense
    double totalExpense = calculateTotalExpense(expenses, 5);
    printf("Total expense: $%.2lf\n", totalExpense);

    // Calculate the average expense
    double averageExpense = calculateAverageExpense(expenses, 5);
    printf("Average expense: $%.2lf\n", averageExpense);

    // Sort the expenses by name
    qsort(expenses, 5, sizeof(Expense), compareExpensesByName);
    printf("Expenses sorted by name:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s: $%.2lf\n", expenses[i].name, expenses[i].amount);
    }

    // Sort the expenses by category
    qsort(expenses, 5, sizeof(Expense), compareExpensesByCategory);
    printf("Expenses sorted by category:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s: $%.2lf\n", expenses[i].category, expenses[i].amount);
    }

    return 0;
}