//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to create expense tracker
void createExpenseTracker() {
    // Create expense tracker file
    FILE *fp = fopen("expense_tracker.txt", "w");
    if (fp == NULL) {
        printf("Error creating expense tracker file.\n");
        return;
    }
    fclose(fp);
}

// Function to add expense
void addExpense(int amount) {
    // Open expense tracker file
    FILE *fp = fopen("expense_tracker.txt", "a");
    if (fp == NULL) {
        printf("Error opening expense tracker file.\n");
        return;
    }

    // Add expense to file
    fprintf(fp, "%d\n", amount);
    fclose(fp);
}

// Function to display expenses
void displayExpenses() {
    // Open expense tracker file
    FILE *fp = fopen("expense_tracker.txt", "r");
    if (fp == NULL) {
        printf("Error opening expense tracker file.\n");
        return;
    }

    // Display expenses
    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        printf("%s\n", line);
    }
    fclose(fp);
}

// Function to clear expenses
void clearExpenses() {
    // Open expense tracker file
    FILE *fp = fopen("expense_tracker.txt", "w");
    if (fp == NULL) {
        printf("Error opening expense tracker file.\n");
        return;
    }

    // Clear expenses from file
    fclose(fp);
}

int main() {
    // Create expense tracker file
    createExpenseTracker();

    // Add expenses
    addExpense(100);
    addExpense(200);
    addExpense(300);

    // Display expenses
    displayExpenses();

    // Clear expenses
    clearExpenses();

    // Display expenses again
    displayExpenses();

    return 0;
}