//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: safe
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store financial data
typedef struct FinancialData {
    char name[20];
    int age;
    double income;
    double expenses;
    double savings;
} FinancialData;

// Function to calculate total savings
double calculateTotalSavings(FinancialData *data) {
    return data->savings + data->income * 0.1;
}

// Function to calculate monthly expenses
double calculateMonthlyExpenses(FinancialData *data) {
    return data->expenses / 12;
}

// Function to generate a financial report
void generateFinancialReport(FinancialData *data) {
    printf("\nFinancial Report for %s", data->name);

    printf("\nAge: %d", data->age);

    printf("\nIncome: $%.2lf", data->income);

    printf("\nExpenses: $%.2lf", data->expenses);

    printf("\nSavings: $%.2lf", data->savings);

    printf("\nTotal Savings: $%.2lf", calculateTotalSavings(data));

    printf("\nMonthly Expenses: $%.2lf", calculateMonthlyExpenses(data));
}

int main() {
    // Create a financial data structure
    FinancialData data;

    // Populate the data structure
    strcpy(data.name, "John Doe");
    data.age = 25;
    data.income = 50000;
    data.expenses = 2000;
    data.savings = 10000;

    // Generate a financial report
    generateFinancialReport(&data);

    return 0;
}