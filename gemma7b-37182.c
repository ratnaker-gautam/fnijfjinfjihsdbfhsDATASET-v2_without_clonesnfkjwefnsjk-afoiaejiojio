//Gemma-7B DATASET v1.0 Category: Expense Tracker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Define an array of 10 expense items
    char expense_items[10][20] = {
        "Groceries",
        "Transportation",
        "Dining",
        "Entertainment",
        "Clothing",
        "Electronics",
        "Health",
        "Other Expenses",
        "Rent",
        "Utilities"
    };

    // Define an array of 12 expense amounts
    int expense_amounts[12] = {
        200,
        50,
        75,
        25,
        10,
        50,
        20,
        30,
        150,
        75,
        20,
        10
    };

    // Calculate the total expense
    int total_expense = 0;
    for (int i = 0; i < 12; i++) {
        total_expense += expense_amounts[i];
    }

    // Display the expense items and amounts
    printf("**Expense Items:**\n");
    for (int i = 0; i < 10; i++) {
        printf("%s: %d\n", expense_items[i], expense_amounts[i]);
    }

    // Display the total expense
    printf("\nTotal Expense: $%d\n", total_expense);

    return 0;
}