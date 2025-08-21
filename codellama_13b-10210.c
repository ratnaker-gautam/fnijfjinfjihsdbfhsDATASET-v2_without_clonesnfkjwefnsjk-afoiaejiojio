//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for the expense
struct Expense {
    char category[30];
    char description[100];
    double amount;
    char date[10];
};

// Define the function to add an expense
void addExpense(struct Expense *expenses, int *numExpenses, char *category, char *description, double amount, char *date) {
    // Check if the number of expenses has reached the maximum
    if (*numExpenses >= 100) {
        printf("Maximum number of expenses reached.\n");
        return;
    }

    // Copy the category, description, amount, and date to the expense
    strcpy(expenses[*numExpenses].category, category);
    strcpy(expenses[*numExpenses].description, description);
    expenses[*numExpenses].amount = amount;
    strcpy(expenses[*numExpenses].date, date);

    // Increment the number of expenses
    (*numExpenses)++;
}

// Define the function to print the expenses
void printExpenses(struct Expense *expenses, int numExpenses) {
    // Print the expenses
    for (int i = 0; i < numExpenses; i++) {
        printf("%d. %s - %s - %.2f - %s\n", i + 1, expenses[i].category, expenses[i].description, expenses[i].amount, expenses[i].date);
    }
}

// Define the function to calculate the total expenses
double calculateTotalExpenses(struct Expense *expenses, int numExpenses) {
    // Initialize the total to 0
    double total = 0;

    // Calculate the total expenses
    for (int i = 0; i < numExpenses; i++) {
        total += expenses[i].amount;
    }

    // Return the total
    return total;
}

// Define the function to delete an expense
void deleteExpense(struct Expense *expenses, int *numExpenses, int index) {
    // Check if the index is valid
    if (index < 0 || index >= *numExpenses) {
        printf("Invalid index.\n");
        return;
    }

    // Decrement the number of expenses
    (*numExpenses)--;

    // Move the expenses to the left
    for (int i = index; i < *numExpenses; i++) {
        expenses[i] = expenses[i + 1];
    }
}

int main() {
    // Initialize the expenses array
    struct Expense expenses[100];
    int numExpenses = 0;

    // Add some expenses
    addExpense(expenses, &numExpenses, "Food", "Lunch", 15.50, "2023-02-01");
    addExpense(expenses, &numExpenses, "Food", "Dinner", 25.00, "2023-02-02");
    addExpense(expenses, &numExpenses, "Grocery", "Milk", 2.50, "2023-02-03");
    addExpense(expenses, &numExpenses, "Grocery", "Eggs", 3.50, "2023-02-04");
    addExpense(expenses, &numExpenses, "Grocery", "Bread", 5.00, "2023-02-05");

    // Print the expenses
    printExpenses(expenses, numExpenses);

    // Calculate the total expenses
    double total = calculateTotalExpenses(expenses, numExpenses);
    printf("Total expenses: %.2f\n", total);

    // Delete an expense
    deleteExpense(expenses, &numExpenses, 2);

    // Print the expenses again
    printExpenses(expenses, numExpenses);

    return 0;
}