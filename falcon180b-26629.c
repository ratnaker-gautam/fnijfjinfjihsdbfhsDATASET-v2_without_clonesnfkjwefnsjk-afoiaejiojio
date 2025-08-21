//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 100

// Define the structure for an expense
typedef struct {
    char description[50];
    float amount;
    char category[20];
} Expense;

// Function to add an expense to the list
void add_expense(Expense expenses[], int num_expenses, char* desc, float amt, char* cat) {
    if (num_expenses < MAX_EXPENSES) {
        strcpy(expenses[num_expenses].description, desc);
        expenses[num_expenses].amount = amt;
        strcpy(expenses[num_expenses].category, cat);
        num_expenses++;
    } else {
        printf("Error: Maximum number of expenses reached.\n");
    }
}

// Function to display the list of expenses
void display_expenses(Expense expenses[], int num_expenses) {
    if (num_expenses > 0) {
        printf("Expense List:\n");
        printf("%-50s %-20s %-10s\n", "Description", "Category", "Amount");
        for (int i = 0; i < num_expenses; i++) {
            printf("%-50s %-20s $%.2f\n", expenses[i].description, expenses[i].category, expenses[i].amount);
        }
    } else {
        printf("No expenses added yet.\n");
    }
}

// Function to calculate the total amount spent in each category
void calculate_category_totals(Expense expenses[], int num_expenses) {
    printf("\nCategory Totals:\n");
    for (int i = 0; i < num_expenses; i++) {
        char category[20] = {0};
        strcpy(category, expenses[i].category);
        int j;
        for (j = i + 1; j < num_expenses; j++) {
            if (strcmp(expenses[j].category, category) == 0) {
                expenses[i].amount += expenses[j].amount;
                expenses[j].amount = 0;
            }
        }
        printf("%-20s: $%.2f\n", category, expenses[i].amount);
    }
}

int main() {
    Expense expenses[MAX_EXPENSES];
    int num_expenses = 0;

    // Initialize the list of expenses
    for (int i = 0; i < MAX_EXPENSES; i++) {
        expenses[i].amount = 0;
        strcpy(expenses[i].description, "");
        strcpy(expenses[i].category, "");
    }

    // Example usage
    add_expense(expenses, num_expenses, "Groceries", 50.00, "Food");
    add_expense(expenses, num_expenses, "Rent", 1000.00, "Housing");
    add_expense(expenses, num_expenses, "Utilities", 150.00, "Housing");
    add_expense(expenses, num_expenses, "Gas", 25.00, "Transportation");
    add_expense(expenses, num_expenses, "Clothing", 75.00, "Shopping");

    printf("\nExpense List:\n");
    display_expenses(expenses, num_expenses);

    printf("\nCategory Totals:\n");
    calculate_category_totals(expenses, num_expenses);

    return 0;
}