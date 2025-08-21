//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store personal finance data
typedef struct PersonalFinanceData
{
    char name[50];
    int age;
    double income;
    double expenses;
    double savings;
    double investments;
} PersonalFinanceData;

// Function to calculate total net worth
double calculateNetWorth(PersonalFinanceData data)
{
    double netWorth = data.savings + data.investments - data.expenses;
    return netWorth;
}

// Function to print personal finance data
void printPersonalFinanceData(PersonalFinanceData data)
{
    printf("Name: %s\n", data.name);
    printf("Age: %d\n", data.age);
    printf("Income: %.2lf\n", data.income);
    printf("Expenses: %.2lf\n", data.expenses);
    printf("Savings: %.2lf\n", data.savings);
    printf("Investments: %.2lf\n", data.investments);
    printf("Total Net Worth: %.2lf\n", calculateNetWorth(data));
}

int main()
{
    // Create a personal finance data structure
    PersonalFinanceData data;

    // Initialize the personal finance data structure
    strcpy(data.name, "John Doe");
    data.age = 30;
    data.income = 50000;
    data.expenses = 20000;
    data.savings = 10000;
    data.investments = 20000;

    // Print the personal finance data
    printPersonalFinanceData(data);

    return 0;
}