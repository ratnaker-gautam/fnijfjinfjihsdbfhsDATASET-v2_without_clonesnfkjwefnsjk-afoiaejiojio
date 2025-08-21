//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
    char description[100];
    float amount;
    int category;
} Expense;

// Define the categories of expenses
typedef enum {
    FOOD,
    TRANSPORTATION,
    ENTERTAINMENT,
    OTHER
} Category;

// Function to add an expense
void addExpense(Expense expenses[], int *numExpenses, char *description, float amount, int category) {
    // Check if the number of expenses has reached the maximum
    if (*numExpenses >= MAX_EXPENSES) {
        printf("Error: The maximum number of expenses has been reached.\n");
        return;
    }

    // Add the expense to the array
    strcpy(expenses[*numExpenses].description, description);
    expenses[*numExpenses].amount = amount;
    expenses[*numExpenses].category = category;

    // Increment the number of expenses
    (*numExpenses)++;
}

// Function to print the expenses
void printExpenses(Expense expenses[], int numExpenses) {
    // Print the header
    printf("%-20s\t%-10s\t%-10s\n", "Description", "Amount", "Category");

    // Print the expenses
    for (int i = 0; i < numExpenses; i++) {
        printf("%-20s\t%-10.2f\t", expenses[i].description, expenses[i].amount);

        // Print the category
        switch (expenses[i].category) {
            case FOOD:
                printf("Food");
                break;
            case TRANSPORTATION:
                printf("Transportation");
                break;
            case ENTERTAINMENT:
                printf("Entertainment");
                break;
            case OTHER:
                printf("Other");
                break;
        }

        printf("\n");
    }
}

// Function to get the total expenses
float getTotalExpenses(Expense expenses[], int numExpenses) {
    float total = 0;

    for (int i = 0; i < numExpenses; i++) {
        total += expenses[i].amount;
    }

    return total;
}

// Function to get the average expenses
float getAverageExpenses(Expense expenses[], int numExpenses) {
    float total = getTotalExpenses(expenses, numExpenses);

    float average = total / numExpenses;

    return average;
}

// Function to get the maximum expenses
float getMaxExpenses(Expense expenses[], int numExpenses) {
    float max = expenses[0].amount;

    for (int i = 1; i < numExpenses; i++) {
        if (expenses[i].amount > max) {
            max = expenses[i].amount;
        }
    }

    return max;
}

// Function to get the minimum expenses
float getMinExpenses(Expense expenses[], int numExpenses) {
    float min = expenses[0].amount;

    for (int i = 1; i < numExpenses; i++) {
        if (expenses[i].amount < min) {
            min = expenses[i].amount;
        }
    }

    return min;
}

// Function to get the expenses by category
float getExpensesByCategory(Expense expenses[], int numExpenses, int category) {
    float total = 0;

    for (int i = 0; i < numExpenses; i++) {
        if (expenses[i].category == category) {
            total += expenses[i].amount;
        }
    }

    return total;
}

// Main function
int main() {
    // Declare the array of expenses
    Expense expenses[MAX_EXPENSES];

    // Declare the number of expenses
    int numExpenses = 0;

    // Add some sample expenses
    addExpense(expenses, &numExpenses, "Groceries", 100.00, FOOD);
    addExpense(expenses, &numExpenses, "Gas", 50.00, TRANSPORTATION);
    addExpense(expenses, &numExpenses, "Movie tickets", 20.00, ENTERTAINMENT);
    addExpense(expenses, &numExpenses, "Other", 30.00, OTHER);

    // Print the expenses
    printExpenses(expenses, numExpenses);

    // Get the total expenses
    float totalExpenses = getTotalExpenses(expenses, numExpenses);

    // Get the average expenses
    float averageExpenses = getAverageExpenses(expenses, numExpenses);

    // Get the maximum expenses
    float maxExpenses = getMaxExpenses(expenses, numExpenses);

    // Get the minimum expenses
    float minExpenses = getMinExpenses(expenses, numExpenses);

    // Get the expenses by category
    float foodExpenses = getExpensesByCategory(expenses, numExpenses, FOOD);
    float transportationExpenses = getExpensesByCategory(expenses, numExpenses, TRANSPORTATION);
    float entertainmentExpenses = getExpensesByCategory(expenses, numExpenses, ENTERTAINMENT);
    float otherExpenses = getExpensesByCategory(expenses, numExpenses, OTHER);

    // Print the summary
    printf("\n");
    printf("Total expenses: $%.2f\n", totalExpenses);
    printf("Average expenses: $%.2f\n", averageExpenses);
    printf("Maximum expenses: $%.2f\n", maxExpenses);
    printf("Minimum expenses: $%.2f\n", minExpenses);
    printf("\n");
    printf("Food expenses: $%.2f\n", foodExpenses);
    printf("Transportation expenses: $%.2f\n", transportationExpenses);
    printf("Entertainment expenses: $%.2f\n", entertainmentExpenses);
    printf("Other expenses: $%.2f\n", otherExpenses);

    return 0;
}