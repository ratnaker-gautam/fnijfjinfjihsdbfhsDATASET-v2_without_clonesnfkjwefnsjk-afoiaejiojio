//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: ultraprecise
#include <stdio.h>
#include <math.h>

// Define the personal finance planner structure
typedef struct PersonalFinancePlanner {
    char name[20];
    int age;
    double income;
    double expenses;
    double savings;
    double investments;
    double debt;
} PersonalFinancePlanner;

// Function to calculate the total net worth
double calculateNetWorth(PersonalFinancePlanner planner) {
    double totalNetWorth = planner.savings + planner.investments - planner.debt;
    return totalNetWorth;
}

// Function to calculate the monthly expenses
double calculateMonthlyExpenses(PersonalFinancePlanner planner) {
    double totalExpenses = planner.expenses / 12;
    return totalExpenses;
}

// Function to calculate the savings goal
double calculateSavingsGoal(PersonalFinancePlanner planner) {
    double savingsGoal = planner.income * 0.2 - calculateMonthlyExpenses(planner);
    return savingsGoal;
}

// Function to calculate the investment return
double calculateInvestmentReturn(PersonalFinancePlanner planner) {
    double investmentReturn = (planner.investments * 0.05) / planner.investments;
    return investmentReturn;
}

int main() {
    // Create a personal finance planner structure
    PersonalFinancePlanner planner;

    // Populate the structure with sample data
    strcpy(planner.name, "John Doe");
    planner.age = 30;
    planner.income = 50000;
    planner.expenses = 20000;
    planner.savings = 10000;
    planner.investments = 20000;
    planner.debt = 5000;

    // Calculate the total net worth
    double totalNetWorth = calculateNetWorth(planner);

    // Calculate the monthly expenses
    double totalExpenses = calculateMonthlyExpenses(planner);

    // Calculate the savings goal
    double savingsGoal = calculateSavingsGoal(planner);

    // Calculate the investment return
    double investmentReturn = calculateInvestmentReturn(planner);

    // Print the results
    printf("Name: %s\n", planner.name);
    printf("Age: %d\n", planner.age);
    printf("Income: $%.2lf\n", planner.income);
    printf("Expenses: $%.2lf\n", planner.expenses);
    printf("Savings: $%.2lf\n", planner.savings);
    printf("Investments: $%.2lf\n", planner.investments);
    printf("Debt: $%.2lf\n", planner.debt);
    printf("Total Net Worth: $%.2lf\n", totalNetWorth);
    printf("Monthly Expenses: $%.2lf\n", totalExpenses);
    printf("Savings Goal: $%.2lf\n", savingsGoal);
    printf("Investment Return: %.2f%\n", investmentReturn);

    return 0;
}