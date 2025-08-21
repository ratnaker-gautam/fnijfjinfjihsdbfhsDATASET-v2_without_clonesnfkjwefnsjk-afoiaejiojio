//Code Llama-13B DATASET v1.0 Category: Personal Finance Planner ; Style: careful
// Personal Finance Planner

#include <stdio.h>
#include <stdlib.h>

// Define struct to store user's financial information
typedef struct {
    char name[50];
    float income;
    float expenses[10];
    float savings;
    float debt[5];
} User;

// Function to calculate total expenses
float calculate_total_expenses(User* user) {
    float total = 0.0;
    for (int i = 0; i < 10; i++) {
        total += user->expenses[i];
    }
    return total;
}

// Function to calculate total debt
float calculate_total_debt(User* user) {
    float total = 0.0;
    for (int i = 0; i < 5; i++) {
        total += user->debt[i];
    }
    return total;
}

// Function to calculate total monthly expenses
float calculate_total_monthly_expenses(User* user) {
    return calculate_total_expenses(user) + calculate_total_debt(user);
}

// Function to calculate net income
float calculate_net_income(User* user) {
    return user->income - calculate_total_monthly_expenses(user);
}

// Function to calculate savings rate
float calculate_savings_rate(User* user) {
    return (user->savings / calculate_net_income(user)) * 100.0;
}

// Function to calculate debt-to-income ratio
float calculate_debt_to_income_ratio(User* user) {
    return calculate_total_debt(user) / user->income;
}

// Main function
int main() {
    // Initialize user struct
    User user = {
        "John Doe",
        5000.0,
        {1000.0, 200.0, 300.0, 400.0, 500.0, 600.0, 700.0, 800.0, 900.0, 1000.0},
        2000.0,
        {1000.0, 200.0, 300.0, 400.0, 500.0}
    };

    // Calculate total expenses
    float total_expenses = calculate_total_expenses(&user);

    // Calculate total debt
    float total_debt = calculate_total_debt(&user);

    // Calculate total monthly expenses
    float total_monthly_expenses = calculate_total_monthly_expenses(&user);

    // Calculate net income
    float net_income = calculate_net_income(&user);

    // Calculate savings rate
    float savings_rate = calculate_savings_rate(&user);

    // Calculate debt-to-income ratio
    float debt_to_income_ratio = calculate_debt_to_income_ratio(&user);

    // Print results
    printf("Total expenses: $%.2f\n", total_expenses);
    printf("Total debt: $%.2f\n", total_debt);
    printf("Total monthly expenses: $%.2f\n", total_monthly_expenses);
    printf("Net income: $%.2f\n", net_income);
    printf("Savings rate: %.2f%%\n", savings_rate);
    printf("Debt-to-income ratio: %.2f\n", debt_to_income_ratio);

    return 0;
}