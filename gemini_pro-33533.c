//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
} expense_t;

expense_t expenses[MAX_EXPENSES];
int num_expenses = 0;

void add_expense(char *name, float amount) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Too many expenses.\n");
        return;
    }

    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    num_expenses++;
}

void print_expenses() {
    for (int i = 0; i < num_expenses; i++) {
        printf("%s: %0.2f\n", expenses[i].name, expenses[i].amount);
    }
}

float calculate_total() {
    float total = 0;
    for (int i = 0; i < num_expenses; i++) {
        total += expenses[i].amount;
    }
    return total;
}

int main() {
    char name[MAX_NAME_LENGTH];
    float amount;

    // Add some sample expenses
    add_expense("Groceries", 50);
    add_expense("Gas", 25);
    add_expense("Coffee", 5);

    // Print the expenses
    print_expenses();

    // Calculate the total
    float total = calculate_total();
    printf("Total: %0.2f\n", total);

    return 0;
}