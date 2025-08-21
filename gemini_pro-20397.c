//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of transactions that can be stored.
#define MAX_TRANSACTIONS 100

// Define the structure of a transaction.
typedef struct transaction {
    char description[50];
    double amount;
    char type[10];
} transaction;

// Define the structure of a personal finance planner.
typedef struct personal_finance_planner {
    transaction transactions[MAX_TRANSACTIONS];
    int num_transactions;
    double total_income;
    double total_expenses;
    double net_worth;
} personal_finance_planner;

// Create a new personal finance planner.
personal_finance_planner* create_personal_finance_planner() {
    personal_finance_planner* planner = malloc(sizeof(personal_finance_planner));
    if (planner == NULL) {
        return NULL;
    }
    planner->num_transactions = 0;
    planner->total_income = 0;
    planner->total_expenses = 0;
    planner->net_worth = 0;
    return planner;
}

// Add a transaction to a personal finance planner.
void add_transaction(personal_finance_planner* planner, transaction* transaction) {
    if (planner->num_transactions >= MAX_TRANSACTIONS) {
        return;
    }
    planner->transactions[planner->num_transactions] = *transaction;
    planner->num_transactions++;
    if (strcmp(transaction->type, "income") == 0) {
        planner->total_income += transaction->amount;
    } else if (strcmp(transaction->type, "expense") == 0) {
        planner->total_expenses += transaction->amount;
    }
    planner->net_worth = planner->total_income - planner->total_expenses;
}

// Print the transactions in a personal finance planner.
void print_transactions(personal_finance_planner* planner) {
    for (int i = 0; i < planner->num_transactions; i++) {
        printf("%s: $%.2f (%s)\n", planner->transactions[i].description, planner->transactions[i].amount, planner->transactions[i].type);
    }
}

// Print the summary of a personal finance planner.
void print_summary(personal_finance_planner* planner) {
    printf("Total Income: $%.2f\n", planner->total_income);
    printf("Total Expenses: $%.2f\n", planner->total_expenses);
    printf("Net Worth: $%.2f\n", planner->net_worth);
}

// Free the memory allocated to a personal finance planner.
void free_personal_finance_planner(personal_finance_planner* planner) {
    free(planner);
}

// Main function.
int main() {
    // Create a personal finance planner.
    personal_finance_planner* planner = create_personal_finance_planner();
    if (planner == NULL) {
        return EXIT_FAILURE;
    }

    // Add some transactions to the planner.
    transaction transaction1 = {"Salary", 2000, "income"};
    add_transaction(planner, &transaction1);
    transaction transaction2 = {"Rent", 1000, "expense"};
    add_transaction(planner, &transaction2);
    transaction transaction3 = {"Groceries", 200, "expense"};
    add_transaction(planner, &transaction3);
    transaction transaction4 = {"Dividend", 100, "income"};
    add_transaction(planner, &transaction4);
    transaction transaction5 = {"Entertainment", 100, "expense"};
    add_transaction(planner, &transaction5);

    // Print the transactions in the planner.
    print_transactions(planner);

    // Print the summary of the planner.
    print_summary(planner);

    // Free the memory allocated to the planner.
    free_personal_finance_planner(planner);

    return EXIT_SUCCESS;
}