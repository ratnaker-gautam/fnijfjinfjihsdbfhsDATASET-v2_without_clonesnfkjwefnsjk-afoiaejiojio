//Code Llama-13B DATASET v1.0 Category: Personal Finance Planner ; Style: visionary
// Personal Finance Planner

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for each financial transaction
struct Transaction {
    char type[10]; // "Income" or "Expense"
    char description[50];
    double amount;
};

// Define the structure for the financial plan
struct FinancialPlan {
    double income;
    double expenses;
    double savings;
    double net_worth;
    double debt;
};

// Function to calculate the net worth of the plan
void calculate_net_worth(struct FinancialPlan *plan) {
    plan->net_worth = plan->income - plan->expenses + plan->savings;
}

// Function to add a transaction to the plan
void add_transaction(struct FinancialPlan *plan, struct Transaction *transaction) {
    if (strcmp(transaction->type, "Income") == 0) {
        plan->income += transaction->amount;
    } else if (strcmp(transaction->type, "Expense") == 0) {
        plan->expenses += transaction->amount;
    } else if (strcmp(transaction->type, "Savings") == 0) {
        plan->savings += transaction->amount;
    }
    calculate_net_worth(plan);
}

// Function to print the plan
void print_plan(struct FinancialPlan *plan) {
    printf("Income: $%.2f\n", plan->income);
    printf("Expenses: $%.2f\n", plan->expenses);
    printf("Savings: $%.2f\n", plan->savings);
    printf("Net Worth: $%.2f\n", plan->net_worth);
    printf("Debt: $%.2f\n", plan->debt);
}

// Main function
int main() {
    // Initialize the financial plan
    struct FinancialPlan plan;
    plan.income = 0.0;
    plan.expenses = 0.0;
    plan.savings = 0.0;
    plan.net_worth = 0.0;
    plan.debt = 0.0;

    // Initialize the transaction structure
    struct Transaction transaction;
    strcpy(transaction.type, "Income");
    strcpy(transaction.description, "Salary");
    transaction.amount = 5000.00;

    // Add the transaction to the plan
    add_transaction(&plan, &transaction);

    // Print the plan
    print_plan(&plan);

    return 0;
}