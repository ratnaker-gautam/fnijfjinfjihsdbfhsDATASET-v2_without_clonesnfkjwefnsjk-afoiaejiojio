//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Structure to represent an expense
typedef struct Expense {
    char *description;
    double amount;
    double time;
} Expense;

// Function to compare expenses by time (used for sorting)
int compareExpensesByTime(const void *a, const void *b) {
    const Expense *expense1 = (const Expense *)a;
    const Expense *expense2 = (const Expense *)b;

    return expense1->time - expense2->time;
}

// Function to calculate the average expense over a given time period
double calculateAverageExpense(const Expense *expenses, int numExpenses, double startTime, double endTime) {
    if (numExpenses == 0) {
        return 0.0;
    }

    double totalExpense = 0.0;
    int numExpensesInPeriod = 0;

    for (int i = 0; i < numExpenses; i++) {
        if (expenses[i].time >= startTime && expenses[i].time <= endTime) {
            totalExpense += expenses[i].amount;
            numExpensesInPeriod++;
        }
    }

    return totalExpense / numExpensesInPeriod;
}

// Function to print the expenses in a given time period
void printExpensesInPeriod(const Expense *expenses, int numExpenses, double startTime, double endTime) {
    printf("Expenses in period from %.2f to %.2f:\n", startTime, endTime);

    for (int i = 0; i < numExpenses; i++) {
        if (expenses[i].time >= startTime && expenses[i].time <= endTime) {
            printf("  - %.2f: %s\n", expenses[i].time, expenses[i].description);
        }
    }
}

// Main function
int main() {
    // Initialize an array of expenses
    Expense expenses[] = {
        { "Coffee", 2.50, 10.0 },
        { "Lunch", 10.00, 12.0 },
        { "Movie", 15.00, 19.0 },
        { "Dinner", 20.00, 21.0 },
        { "Gas", 30.00, 23.0 },
        { "Rent", 1000.00, 30.0 },
    };

    // Sort the expenses by time
    qsort(expenses, sizeof(expenses) / sizeof(Expense), sizeof(Expense), compareExpensesByTime);

    // Print the expenses
    printf("Expenses:\n");
    for (int i = 0; i < sizeof(expenses) / sizeof(Expense); i++) {
        printf("  - %.2f: %s\n", expenses[i].time, expenses[i].description);
    }

    // Calculate the average expense over the past 24 hours
    double averageExpensePast24Hours = calculateAverageExpense(expenses, sizeof(expenses) / sizeof(Expense), fmax(0.0, expenses[0].time - 24.0), expenses[0].time);
    printf("Average expense over the past 24 hours: %.2f\n", averageExpensePast24Hours);

    // Print the expenses in the past 24 hours
    printExpensesInPeriod(expenses, sizeof(expenses) / sizeof(Expense), fmax(0.0, expenses[0].time - 24.0), expenses[0].time);

    return 0;
}