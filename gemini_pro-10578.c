//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define some "post-apocalyptic" constants
#define CURRENCY "Caps"
#define MAX_EXPENSES 100
#define MAX_EXPENSE_LEN 100

typedef struct {
    char description[MAX_EXPENSE_LEN];
    int amount;
    char date[20];
} expense_t;

expense_t expenses[MAX_EXPENSES];
int num_expenses = 0;

// Function to add a new expense
void add_expense(char *description, int amount, char *date) {
    // Check if we have reached the maximum number of expenses
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    // Copy the description, amount, and date into the new expense
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].date, date);

    // Increment the number of expenses
    num_expenses++;
}

// Function to print all expenses
void print_expenses() {
    // Print the header
    printf("--------------------------------------------------------------------------------\n");
    printf("| Description | Amount | Date | \n");
    printf("--------------------------------------------------------------------------------\n");

    // Print each expense
    for (int i = 0; i < num_expenses; i++) {
        printf("| %-50s | %-6d | %-10s | \n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }

    // Print the footer
    printf("--------------------------------------------------------------------------------\n");
}

// Function to get the total amount of expenses
int get_total_amount() {
    int total = 0;

    for (int i = 0; i < num_expenses; i++) {
        total += expenses[i].amount;
    }

    return total;
}

// Function to get the average amount of expenses
int get_average_amount() {
    int average = 0;

    if (num_expenses > 0) {
        average = get_total_amount() / num_expenses;
    }

    return average;
}

// Function to get the most expensive expense
expense_t get_most_expensive_expense() {
    expense_t most_expensive = { "", 0, "" };

    for (int i = 0; i < num_expenses; i++) {
        if (expenses[i].amount > most_expensive.amount) {
            most_expensive = expenses[i];
        }
    }

    return most_expensive;
}

// Function to get the least expensive expense
expense_t get_least_expensive_expense() {
    expense_t least_expensive = { "", 0, "" };

    for (int i = 0; i < num_expenses; i++) {
        if (expenses[i].amount < least_expensive.amount) {
            least_expensive = expenses[i];
        }
    }

    return least_expensive;
}

// Function to get the most recent expense
expense_t get_most_recent_expense() {
    expense_t most_recent = { "", 0, "" };

    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].date, most_recent.date) > 0) {
            most_recent = expenses[i];
        }
    }

    return most_recent;
}

// Function to get the least recent expense
expense_t get_least_recent_expense() {
    expense_t least_recent = { "", 0, "" };

    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].date, least_recent.date) < 0) {
            least_recent = expenses[i];
        }
    }

    return least_recent;
}

// Function to get the total amount of expenses for a given category
int get_total_amount_for_category(char *category) {
    int total = 0;

    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].description, category) == 0) {
            total += expenses[i].amount;
        }
    }

    return total;
}

int main() {
    // Add some sample expenses
    add_expense("Food", 100, "2023-01-01");
    add_expense("Water", 50, "2023-01-02");
    add_expense("Medicine", 150, "2023-01-03");
    add_expense("Ammunition", 200, "2023-01-04");
    add_expense("Fuel", 100, "2023-01-05");

    // Print the expenses
    print_expenses();

    // Get the total amount of expenses
    int total_amount = get_total_amount();
    printf("Total amount: %d %s\n", total_amount, CURRENCY);

    // Get the average amount of expenses
    int average_amount = get_average_amount();
    printf("Average amount: %d %s\n", average_amount, CURRENCY);

    // Get the most expensive expense
    expense_t most_expensive = get_most_expensive_expense();
    printf("Most expensive expense: %s (%d %s)\n", most_expensive.description, most_expensive.amount, CURRENCY);

    // Get the least expensive expense
    expense_t least_expensive = get_least_expensive_expense();
    printf("Least expensive expense: %s (%d %s)\n", least_expensive.description, least_expensive.amount, CURRENCY);

    // Get the most recent expense
    expense_t most_recent = get_most_recent_expense();
    printf("Most recent expense: %s (%d %s)\n", most_recent.description, most_recent.amount, CURRENCY);

    // Get the least recent expense
    expense_t least_recent = get_least_recent_expense();
    printf("Least recent expense: %s (%d %s)\n", least_recent.description, least_recent.amount, CURRENCY);

    // Get the total amount of expenses for a given category
    int total_amount_for_food = get_total_amount_for_category("Food");
    printf("Total amount for food: %d %s\n", total_amount_for_food, CURRENCY);

    return 0;
}