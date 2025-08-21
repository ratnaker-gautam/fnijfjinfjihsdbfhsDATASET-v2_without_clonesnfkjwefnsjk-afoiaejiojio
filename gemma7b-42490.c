//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store financial data
struct FinanceData {
    char name[20];
    int age;
    double income;
    double expenses;
    double savings;
};

// Create a function to calculate total savings
double calculateTotalSavings(struct FinanceData *data) {
    double totalSavings = data->savings;
    return totalSavings;
}

// Create a function to calculate total expenses
double calculateTotalExpenses(struct FinanceData *data) {
    double totalExpenses = data->expenses;
    return totalExpenses;
}

// Create a function to calculate net worth
double calculateNetWorth(struct FinanceData *data) {
    double totalSavings = calculateTotalSavings(data);
    double totalExpenses = calculateTotalExpenses(data);
    double netWorth = totalSavings - totalExpenses;
    return netWorth;
}

int main() {
    // Create a structure of financial data
    struct FinanceData myData;
    strcpy(myData.name, "John Doe");
    myData.age = 25;
    myData.income = 50000;
    myData.expenses = 20000;
    myData.savings = 10000;

    // Calculate total savings, total expenses, and net worth
    double totalSavings = calculateTotalSavings(&myData);
    double totalExpenses = calculateTotalExpenses(&myData);
    double netWorth = calculateNetWorth(&myData);

    // Print financial data
    printf("Name: %s\n", myData.name);
    printf("Age: %d\n", myData.age);
    printf("Income: $%.2lf\n", myData.income);
    printf("Expenses: $%.2lf\n", totalExpenses);
    printf("Savings: $%.2lf\n", totalSavings);
    printf("Net Worth: $%.2lf\n", netWorth);

    return 0;
}