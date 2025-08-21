//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define struct for personal finance planner
typedef struct {
    char name[50];
    int age;
    float income;
    float expenses;
    float savings;
    float debt;
} FinancePlanner;

// Function to initialize FinancePlanner struct
void initFinancePlanner(FinancePlanner *fp) {
    strcpy(fp->name, "John Doe");
    fp->age = 30;
    fp->income = 5000;
    fp->expenses = 3500;
    fp->savings = 0;
    fp->debt = 2000;
}

// Function to calculate net worth
float calculateNetWorth(FinancePlanner *fp) {
    float netWorth = fp->income - fp->expenses;
    if (netWorth < 0) {
        netWorth = 0;
    }
    return netWorth;
}

// Function to calculate debt-to-income ratio
float calculateDebtToIncomeRatio(FinancePlanner *fp) {
    float ratio = (fp->debt / fp->income) * 100;
    return ratio;
}

// Function to calculate savings rate
float calculateSavingsRate(FinancePlanner *fp) {
    float savingsRate = ((fp->income - fp->expenses) / fp->income) * 100;
    return savingsRate;
}

// Function to print FinancePlanner struct
void printFinancePlanner(FinancePlanner *fp) {
    printf("Name: %s\n", fp->name);
    printf("Age: %d\n", fp->age);
    printf("Income: $%.2f\n", fp->income);
    printf("Expenses: $%.2f\n", fp->expenses);
    printf("Savings: $%.2f\n", fp->savings);
    printf("Debt: $%.2f\n", fp->debt);
    printf("Net Worth: $%.2f\n", calculateNetWorth(fp));
    printf("Debt-to-Income Ratio: %.2f%%\n", calculateDebtToIncomeRatio(fp));
    printf("Savings Rate: %.2f%%\n", calculateSavingsRate(fp));
}

// Example usage of FinancePlanner struct
int main() {
    FinancePlanner fp;
    initFinancePlanner(&fp);
    printFinancePlanner(&fp);
    return 0;
}