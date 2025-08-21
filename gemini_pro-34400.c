//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    char *name;
    double amount;
} Expense;

int main() {
    // Initialize the array of expenses
    Expense expenses[] = {
        {"Rent", 1200.00},
        {"Utilities", 200.00},
        {"Groceries", 400.00},
        {"Transportation", 300.00},
        {"Entertainment", 100.00},
        {"Other", 200.00}
    };

    // Calculate the total expenses
    double total = 0.0;
    for (int i = 0; i < 6; i++) {
        total += expenses[i].amount;
    }

    // Calculate the average expenses
    double average = total / 6;

    // Calculate the median expenses
    double median;
    if (6 % 2 == 0) {
        median = (expenses[6 / 2 - 1].amount + expenses[6 / 2].amount) / 2;
    } else {
        median = expenses[6 / 2].amount;
    }

    // Calculate the standard deviation of expenses
    double variance = 0.0;
    for (int i = 0; i < 6; i++) {
        variance += pow(expenses[i].amount - average, 2);
    }
    double standard_deviation = sqrt(variance / 6);

    // Print the results
    printf("Total expenses: $%.2f\n", total);
    printf("Average expenses: $%.2f\n", average);
    printf("Median expenses: $%.2f\n", median);
    printf("Standard deviation of expenses: $%.2f\n", standard_deviation);

    return 0;
}