//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Expense structure
typedef struct Expense {
    char description[100];
    float amount;
    char category[100];
    char date[100];
} Expense;

// Initialize the expenses array
Expense expenses[1000];
int num_expenses = 0;

// Add an expense
void add_expense(char *description, float amount, char *category, char *date) {
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].category, category);
    strcpy(expenses[num_expenses].date, date);
    num_expenses++;
}

// Print all expenses
void print_expenses() {
    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%.2f\t%s\t%s\n", expenses[i].description, expenses[i].amount, expenses[i].category, expenses[i].date);
    }
}

// Get total expenses
float get_total_expenses() {
    float total = 0;
    for (int i = 0; i < num_expenses; i++) {
        total += expenses[i].amount;
    }
    return total;
}

// Get total expenses by category
float get_total_expenses_by_category(char *category) {
    float total = 0;
    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].category, category) == 0) {
            total += expenses[i].amount;
        }
    }
    return total;
}

// Get total expenses by date
float get_total_expenses_by_date(char *date) {
    float total = 0;
    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].date, date) == 0) {
            total += expenses[i].amount;
        }
    }
    return total;
}

// Main function
int main() {
    // Add some expenses
    add_expense("Groceries", 100.00, "Food", "2023-03-08");
    add_expense("Gas", 50.00, "Transportation", "2023-03-10");
    add_expense("Entertainment", 20.00, "Entertainment", "2023-03-12");

    // Print all expenses
    printf("All expenses:\n");
    print_expenses();

    // Get total expenses
    float total_expenses = get_total_expenses();
    printf("Total expenses: %.2f\n", total_expenses);

    // Get total expenses by category
    float total_expenses_by_category = get_total_expenses_by_category("Food");
    printf("Total expenses by category (Food): %.2f\n", total_expenses_by_category);

    // Get total expenses by date
    float total_expenses_by_date = get_total_expenses_by_date("2023-03-10");
    printf("Total expenses by date (2023-03-10): %.2f\n", total_expenses_by_date);

    return 0;
}