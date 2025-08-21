//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: retro
// Retro Expense Tracker Program

#include <stdio.h>
#include <stdlib.h>

// Define the structure for an expense
struct Expense {
    char category[20];
    char description[50];
    float amount;
    char date[11];
};

// Define the structure for the expense tracker
struct ExpenseTracker {
    struct Expense expenses[100];
    int num_expenses;
};

// Function to add an expense to the tracker
void add_expense(struct ExpenseTracker *tracker, char *category, char *description, float amount, char *date) {
    struct Expense expense;
    strcpy(expense.category, category);
    strcpy(expense.description, description);
    expense.amount = amount;
    strcpy(expense.date, date);
    tracker->expenses[tracker->num_expenses] = expense;
    tracker->num_expenses++;
}

// Function to display the expense tracker
void display_expense_tracker(struct ExpenseTracker *tracker) {
    int i;
    for (i = 0; i < tracker->num_expenses; i++) {
        printf("Category: %s\n", tracker->expenses[i].category);
        printf("Description: %s\n", tracker->expenses[i].description);
        printf("Amount: %.2f\n", tracker->expenses[i].amount);
        printf("Date: %s\n", tracker->expenses[i].date);
        printf("\n");
    }
}

int main() {
    struct ExpenseTracker tracker;
    tracker.num_expenses = 0;

    add_expense(&tracker, "Food", "Restaurant bill", 100.00, "01/01/2023");
    add_expense(&tracker, "Groceries", "Milk and bread", 5.00, "01/02/2023");
    add_expense(&tracker, "Transportation", "Gas for car", 20.00, "01/03/2023");

    display_expense_tracker(&tracker);

    return 0;
}