//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

// Structure to represent an expense
struct expense {
    char name[50];
    double amount;
};

// Structure to represent the tracker
struct tracker {
    int count;
    struct expense expenses[10];
};

// Function to add an expense
void add_expense(struct tracker* tracker, char* name, double amount) {
    struct expense new_expense = {.name = name,.amount = amount };
    if (tracker->count >= 10) {
        printf("Expense tracker is full. Cannot add more expenses.\n");
    } else {
        tracker->expenses[tracker->count++] = new_expense;
        printf("Added expense: %s - %.2lf\n", name, amount);
    }
}

// Function to display the expenses
void display_expenses(struct tracker* tracker) {
    if (tracker->count == 0) {
        printf("Expense tracker is empty.\n");
    } else {
        printf("Expenses:\n");
        for (int i = 0; i < tracker->count; i++) {
            printf("Name: %s, Amount: %.2lf\n", tracker->expenses[i].name, tracker->expenses[i].amount);
        }
    }
}

int main() {
    struct tracker tracker = {.count = 0 };

    // Add expenses
    add_expense(&tracker, "Groceries", 50.00);
    add_expense(&tracker, "Gas", 30.00);
    add_expense(&tracker, "Rent", 800.00);

    // Display expenses
    display_expenses(&tracker);

    return 0;
}