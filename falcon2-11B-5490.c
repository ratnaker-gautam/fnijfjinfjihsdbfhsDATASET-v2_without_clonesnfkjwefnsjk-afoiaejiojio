//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Define the structure for Personal Finance Planner
struct personal_finance_planner {
    int account_balance;
    int income;
    int expenses;
};

// Function to initialize the Personal Finance Planner
void init_planner(struct personal_finance_planner* planner) {
    planner->account_balance = 0;
    planner->income = 0;
    planner->expenses = 0;
}

// Function to add income to the Personal Finance Planner
void add_income(struct personal_finance_planner* planner, int amount) {
    planner->income += amount;
}

// Function to add expenses to the Personal Finance Planner
void add_expenses(struct personal_finance_planner* planner, int amount) {
    planner->expenses += amount;
}

// Function to calculate the net balance of the Personal Finance Planner
int calculate_net_balance(struct personal_finance_planner* planner) {
    return planner->account_balance + planner->income - planner->expenses;
}

// Function to display the Personal Finance Planner details
void display_planner(struct personal_finance_planner* planner) {
    printf("Account Balance: %d\n", planner->account_balance);
    printf("Income: %d\n", planner->income);
    printf("Expenses: %d\n", planner->expenses);
}

// Main function
int main() {
    struct personal_finance_planner planner;
    init_planner(&planner);

    add_income(&planner, 5000);
    add_expenses(&planner, 3000);

    printf("Net Balance: %d\n", calculate_net_balance(&planner));

    display_planner(&planner);

    return 0;
}