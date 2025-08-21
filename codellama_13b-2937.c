//Code Llama-13B DATASET v1.0 Category: Personal Finance Planner ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the financial planner structure
typedef struct {
    double income;
    double expenses;
    double savings;
    double debt;
    double goal;
} FinancialPlanner;

// Define the financial planner methods
void setIncome(FinancialPlanner *planner, double income) {
    planner->income = income;
}

void setExpenses(FinancialPlanner *planner, double expenses) {
    planner->expenses = expenses;
}

void setSavings(FinancialPlanner *planner, double savings) {
    planner->savings = savings;
}

void setDebt(FinancialPlanner *planner, double debt) {
    planner->debt = debt;
}

void setGoal(FinancialPlanner *planner, double goal) {
    planner->goal = goal;
}

double getIncome(FinancialPlanner *planner) {
    return planner->income;
}

double getExpenses(FinancialPlanner *planner) {
    return planner->expenses;
}

double getSavings(FinancialPlanner *planner) {
    return planner->savings;
}

double getDebt(FinancialPlanner *planner) {
    return planner->debt;
}

double getGoal(FinancialPlanner *planner) {
    return planner->goal;
}

double getTotalExpenses(FinancialPlanner *planner) {
    return planner->expenses + planner->debt;
}

double getSavingsRate(FinancialPlanner *planner) {
    return (planner->savings / (planner->income - planner->expenses)) * 100;
}

double getDebtToIncomeRatio(FinancialPlanner *planner) {
    return planner->debt / planner->income;
}

double getGoalProgress(FinancialPlanner *planner) {
    return (planner->savings / planner->goal) * 100;
}

int main() {
    // Create a new financial planner
    FinancialPlanner planner = {0};

    // Set the income, expenses, savings, debt, and goal
    setIncome(&planner, 5000);
    setExpenses(&planner, 2000);
    setSavings(&planner, 1000);
    setDebt(&planner, 500);
    setGoal(&planner, 10000);

    // Print the financial planner's details
    printf("Income: %f\n", getIncome(&planner));
    printf("Expenses: %f\n", getExpenses(&planner));
    printf("Savings: %f\n", getSavings(&planner));
    printf("Debt: %f\n", getDebt(&planner));
    printf("Goal: %f\n", getGoal(&planner));
    printf("Total expenses: %f\n", getTotalExpenses(&planner));
    printf("Savings rate: %f%%\n", getSavingsRate(&planner));
    printf("Debt to income ratio: %f\n", getDebtToIncomeRatio(&planner));
    printf("Goal progress: %f%%\n", getGoalProgress(&planner));

    return 0;
}