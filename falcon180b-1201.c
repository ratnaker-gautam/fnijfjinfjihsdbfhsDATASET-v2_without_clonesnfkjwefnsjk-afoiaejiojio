//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of expenses allowed
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
    char name[50]; // Expense name
    double amount; // Expense amount
} expense;

// Declare the global array of expenses
expense expenses[MAX_EXPENSES];

// Declare the global variable to keep track of the number of expenses
int num_expenses = 0;

// Function to add a new expense
void add_expense() {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Cannot add more expenses.\n");
        return;
    }

    printf("Enter expense name: ");
    scanf("%s", expenses[num_expenses].name);

    printf("Enter expense amount: $");
    scanf("%lf", &expenses[num_expenses].amount);

    num_expenses++;
}

// Function to display all expenses
void display_expenses() {
    printf("\nExpenses:\n");
    printf("===================\n");

    for (int i = 0; i < num_expenses; i++) {
        printf("%d. %s: $%.2lf\n", i+1, expenses[i].name, expenses[i].amount);
    }

    printf("\n");
}

// Function to display the total expenses
double get_total_expenses() {
    double total = 0.0;

    for (int i = 0; i < num_expenses; i++) {
        total += expenses[i].amount;
    }

    return total;
}

// Main function
int main() {
    // Initialize the expenses array
    for (int i = 0; i < MAX_EXPENSES; i++) {
        strcpy(expenses[i].name, "");
        expenses[i].amount = 0.0;
    }

    // Welcome message
    printf("Welcome to the Expense Tracker!\n\n");

    // Main loop
    while (1) {
        printf("\nOptions:\n");
        printf("1. Add expense\n");
        printf("2. Display expenses\n");
        printf("3. Display total expenses\n");
        printf("4. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_expense();
            break;
        case 2:
            display_expenses();
            break;
        case 3:
            double total = get_total_expenses();
            printf("Total expenses: $%.2lf\n", total);
            break;
        case 4:
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}