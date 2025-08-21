//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct expense {
    char *description;
    float amount;
} expense;

int main() {
    // Create an array of expenses
    expense expenses[] = {
        {"Coffee", 2.50},
        {"Lunch", 10.00},
        {"Dinner", 15.00},
        {"Movies", 20.00},
        {"Rent", 1000.00},
        {"Utilities", 200.00},
        {"Car payment", 300.00},
        {"Gas", 100.00},
        {"Groceries", 200.00},
        {"Fun money", 100.00}
    };

    // Calculate the total expenses
    float total = 0;
    for (int i = 0; i < sizeof(expenses) / sizeof(expense); i++) {
        total += expenses[i].amount;
    }

    // Print the total expenses
    printf("Your total expenses are: $%.2f\n", total);

    // Find the most expensive item
    int most_expensive_index = 0;
    for (int i = 1; i < sizeof(expenses) / sizeof(expense); i++) {
        if (expenses[i].amount > expenses[most_expensive_index].amount) {
            most_expensive_index = i;
        }
    }

    // Print the most expensive item
    printf("Your most expensive item is: %s ($%.2f)\n", expenses[most_expensive_index].description, expenses[most_expensive_index].amount);

    // Find the least expensive item
    int least_expensive_index = 0;
    for (int i = 1; i < sizeof(expenses) / sizeof(expense); i++) {
        if (expenses[i].amount < expenses[least_expensive_index].amount) {
            least_expensive_index = i;
        }
    }

    // Print the least expensive item
    printf("Your least expensive item is: %s ($%.2f)\n", expenses[least_expensive_index].description, expenses[least_expensive_index].amount);

    // Free the memory allocated for the expenses array
    for (int i = 0; i < sizeof(expenses) / sizeof(expense); i++) {
        free(expenses[i].description);
    }

    return 0;
}